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
* @todo		改为组件（不应该由自己响应窗口大小，也不应该是Panel的大小，只是单纯的指定大小）
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "render/dl_sprite.h"
#include "render/dl_sprite9.h"
#include "misc/dl_component_use.h"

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

	Background* Clone();

	void Set(gcSprite spr);
	void Set(Sprite9* spr9);

	void Clear();
	/**
	* @brief 设置偏移
	*/
	void SetOffset(const Position& offset);
	/**
	* @brief 设置大小，若设置了填充属性，则作为额外大小使用
	*/
	void SetSize(const Position& size);


	Position GetOffset();
	/**
	* @brief 返回设置的大小
	*/
	Position GetSize();
	/**
	* @brief 返回显示的实际大小
	*/
	Position GetSizeReal();


	Coor* GetCoor()
	{
		return _coor;
	}

	// TODO 刷新
	void SetFixedW(bool fixed) { _bParentW = fixed; }
	void SetFixedH(bool fixed) { _bParentH = fixed; }

	bool IsFixedW() { return _bParentW; }
	bool IsFixedH() { return _bParentH; }

	bool IsPickup();

	void Render();

	void SetOrder(float order);

	void SetUI(bool ui);

	void RenderDebug();

	//! ui缩放变更后会调用
	void RefreshSize();

	Components* GetCpt() { return &_cpt; }

	~Background()
	{
		delete _ui._spr9;
		delete _coor;
	}
private:
	Background() :
		_size{},
		_offset{},
		_bParentW{ false },
		_bParentH{ false },
		_cpt{ this }
	{
		_init_cpt();
	}

	struct UI
	{
		Type _type = Background::Type::NONE;
		gcSprite _spr;
		Sprite9* _spr9 = nullptr;
	};

	Coor* _coor;
	Position _size; // 设置的大小
	Position _offset;
	bool _bParentW; // 填充父节点宽度
	bool _bParentH; // 填充父节点高度
	UI _ui;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Render _cptRender;
	Cpt::IsPickup _cptIsPickup;
	Cpt::GetCoor _cptGetCoor;
	Cpt::RenderDebug _cptRenderDebug;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; }

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&Background::_delete_this, this);
		_cptSetOrder = std::bind(&Background::SetOrder, this, std::placeholders::_1);
		_cptIsPickup = std::bind(&Background::IsPickup, this);
		_cptRender = std::bind(&Background::Render, this);
		_cptGetCoor = std::bind(&Background::GetCoor, this);
		_cptRenderDebug = std::bind(&Background::RenderDebug, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptIsPickup);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor);
		_cpt.PushBack(&_cptRenderDebug);

		_cpt.PushBack(&_cptElemData);
	}

};


}


#endif