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
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "render/dl_sprite.h"
#include "render/dl_sprite9.h"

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
		return ret;
	}

	Background* Clone()
	{
		Background* ret = new Background;
		switch (_ui._type)
		{
		case Type::SPRITE:
			ret->_ui._spr = g_factory->CloneSprite(_ui._spr);
			break;
		case Type::SPRITE9:
			ret->_ui._spr9 = _ui._spr9->Clone();
			break;
		default:
			break;
		}
		ret->_extraSize = _extraSize;
		ret->_offset = _offset;
		return ret;
	}

	void Set(gcSprite spr)
	{
		Clear();

		if (!spr->IsOwnCoor())
		{//为精灵添加一个独立的Coor
			Coor* coor = Coor::Create(spr->GetCoor());
			spr->SetCoor(coor, true);
		}
		_ui._spr = spr;
		_ui._type = Type::SPRITE;
	}
	void Set(Sprite9* spr9)
	{
		Clear();
		_ui._spr9 = spr9;
		_ui._type = Type::SPRITE9;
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

	Size GetSize()
	{
		Size size;
		switch (_ui._type)
		{
		case Type::SPRITE:
			size = toSizeNeg2Zero(_ui._spr->GetSize());
			break;
		case Type::SPRITE9:
			size = _ui._spr9->GetSize();
			break;
		default:
			break;
		}
		return toSizeNeg2Zero(toPoint(size) + _extraSize);
	}

	void SetSize(const Size& size)
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			_ui._spr->SetQuad(createQuad(size, false));
			break;
		case Type::SPRITE9:
			_ui._spr9->SetRect(createRect(size));
			break;
		default:
			break;
		}
	}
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
		switch (_ui._type)
		{
		case Type::SPRITE:
			return _ui._spr->GetCoor();
		case Type::SPRITE9:
			return _ui._spr9->GetCoor();
		default:
			return nullptr;
		}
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
	~Background()
	{
		delete _ui._spr9;
	}
private:
	Background() :
		_extraSize{},
		_offset{}
	{}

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