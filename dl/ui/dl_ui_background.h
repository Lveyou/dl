/**
* @file		dl_ui_background.h
* @brief	作为绘图背景
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-11
*
* @note		可以为只有大小、精灵、9图精灵等
* @todo		改为组件（不应该由自己响应窗口大小）
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "render/dl_sprite.h"
#include "render/dl_sprite9.h"
#include "misc/dl_component.h"

namespace dl::UI
{
//! 绘图背景
class Background
{
public:
	enum class Type
	{
		NONE,
		SPRITE,
		SPRITE9
	};

	static Background* Create()
	{
		Background* ret = new Background;
		ret->_coor = Coor::Create();
		return ret;
	}

	Background* Clone()
	{
		Background* ret = new Background;
		ret->_coor = _coor->Clone();
		switch (_ui._type)
		{
		case Type::SPRITE:
			ret->_ui._spr = g_factory->CloneSprite(_ui._spr);
			ret->_ui._spr->SetCoor(ret->_coor);
			break;
		case Type::SPRITE9:
			ret->_ui._spr9 = _ui._spr9->Clone();
			ret->_ui._spr9->GetCoor()->SetParent(ret->_coor);
			break;
		default:
			break;
		}
		ret->_ui._type = _ui._type;
		ret->_extraSize = _extraSize;
		ret->_offset = _offset;
		return ret;
	}

	void Set(gcSprite spr)
	{
		Clear();
		_ui._spr = spr;
		_ui._type = Type::SPRITE;

		_ui._spr->SetCoor(_coor);
	}
	void Set(Sprite9* spr9)
	{
		Clear();
		_ui._spr9 = spr9;
		_ui._type = Type::SPRITE9;

		_ui._spr9->GetCoor()->SetParent(_coor);
	}

	void Clear()
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			break;
		case Type::SPRITE9:
			delete _ui._spr9;
			_ui._spr9 = nullptr;
			break;
		default:
			break;
		}
		_ui._type = Type::NONE;
	}

	Size GetSize();

	void SetSize(const Size& size);
	/**
	* @brief 设置偏移
	*/
	void SetOffset(const Point& offset)
	{
		_offset = offset;
	}
	Point GetOffset()
	{
		return _offset;
	}
	/**
	* @brief 设置额外大小
	* @note 一般来说还要设置偏移，以居中
	*/
	void SetExtra(const Point& extra)
	{
		_extraSize = extra;
	}
	Point GetExtra()
	{
		return _extraSize;
	}


	Coor* GetCoor()
	{
		return _coor;
	}

	bool IsPickup()
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			return _ui._spr->IsPickup();
		case Type::SPRITE9:
			return _ui._spr9->IsPickup();
		default:
			return false;
		}
	}

	void Render()
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			_ui._spr->Render();
			break;
		case Type::SPRITE9:
			_ui._spr9->Render();
			break;
		default:
			break;
		}
	}

	void SetOrder(float order)
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			_ui._spr->SetOrder(order);
			break;
		case Type::SPRITE9:
			_ui._spr9->SetOrder(order);
			break;
		default:
			break;
		}
	}

	void SetUI(bool ui)
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			_ui._spr->SetUI(ui);
			break;
		case Type::SPRITE9:
			_ui._spr9->SetUI(ui);
			break;
		default:
			break;
		}
	}

	Components* GetCpt() { return &_cpt; }

	~Background()
	{
		delete _ui._spr9;
		delete _coor;
	}
private:
	Background() :
		_cpt{ this },
		_extraSize{},
		_offset{}
	{
		_init_cpt();
	}
	Coor* _coor;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Render _cptRender;
	Cpt::IsPickup _cptIsPickup;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; }

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&Background::_delete_this, this);
		_cptSetOrder = std::bind(&Background::SetOrder, this, std::placeholders::_1);
		_cptIsPickup = std::bind(&Background::IsPickup, this);
		_cptRender = std::bind(&Background::Render, this);
		_cptGetCoor = std::bind(&Background::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptIsPickup);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor);

		_cpt.PushBack(&_cptElemData);
	}

	struct UI
	{
		Type _type		= Background::Type::NONE;
		gcSprite _spr;
		Sprite9* _spr9	= nullptr;
	}_ui;

	Point _extraSize;
	Point _offset;
};


}


#endif