/**
* @file		dl_ui_sprite.h
* @brief	UI之精灵
*
*
* @version	1.0
* @author	lveyou
* @date		22-12-16
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "render/dl_sprite.h"
#include "misc/dl_component_use.h"

namespace dl::UI
{
class Panel;
//! ui精灵
class Sprite
{
public:
	enum class AutoSize
	{
		NONE,		//!< 以自身图形，或设置的大小
		PANEL,		//!< 以父Panel大小
		WINDOW		//!< 以窗口大小（若是Panel成员，且Panel随窗口变化，则请勿使用）
	};
	enum class FillMode
	{
		STATIC,		//!< 静止不变
		STRETCH,	//!< 拉伸填充 
		RATIO_MOVIE,//!< 比例填充 图片全显示，但会留空白
		RATIO_OUT,  //!< 比例填充 图片不部分显示，会超出大小
	};

	/**
	* @brief 创建ui精灵
	* @param[in] spr 精灵
	* @param[in] auto_size 自动大小（会舍弃锚点信息）
	* @param[in] fill_mode 填充模式
	*/
	static Sprite* Create(gcSprite spr, AutoSize auto_size, FillMode fill_mode)
	{
		Sprite* ret = new Sprite; 
		if (!spr->IsOwnCoor())
		{
			Coor* coor = Coor::Create(spr->GetCoor());
			spr->SetCoor(coor, true);
		}
		ret->_spr = spr;
		ret->_spr->SetUI(true);
		ret->SetMode(auto_size, fill_mode);
		ret->SetOrder(Z_DEFAULT_UI);
		return ret;
	}
	/**
	* @brief 创建ui精灵
	* @param[in] spr 精灵
	* @note 以精灵大小创建，舍弃锚点信息
	*/
	static Sprite* Create(gcSprite spr)
	{
		return Create(spr, AutoSize::NONE, FillMode::STATIC);
	}

	void Render()
	{
		_spr->Render();
	}

	bool IsPickup()
	{
		return _spr->IsPickup();
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_spr->SetOrder(order);
	}
	/**
	* @brief 设置显示的大小
	* @param[in] size 大小
	* @note 需要SetMode可能才会生效
	*/
	void SetSize(const Size& size) 
	{ 
		_sizeSet = size;
		SetMode(_autoSize, _fillMode);
	}

	Coor* GetCoor() { return _spr->GetCoor(); }
	gcSprite GetSprite() { return _spr; }

	/**
	* @brief 设置显示模式
	* @note 注释参考Create
	*/
	void SetMode(AutoSize auto_size, FillMode mode);

	FillMode GetFillMode() { return _fillMode; }
	AutoSize GetAutoSize() { return _autoSize; }
	Position GetSize() 
	{ 
		return _spr->GetSize(); 
	}

	void SetElementData(const Align::Direction2& hv);
	void SetEDOrderOffset(int order_offset);

	void SetVisible(bool visible)
	{
		_cptElemData._bRunAble = visible;
	}

	Components* GetCpt() { return &_cpt; }
private:
	Sprite():
		_panel{ nullptr },
		_sizeSet{},
		_cpt{this}
	{
		_init_cpt();
	}

	Panel* _panel;
	gcSprite _spr;
	AutoSize _autoSize;
	FillMode _fillMode;
	Size _sizeSet;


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
		_cptDeleteThis = std::bind(&UI::Sprite::_delete_this, this);
		_cptSetOrder = std::bind(&UI::Sprite::SetOrder, this, std::placeholders::_1);
		_cptIsPickup = std::bind(&UI::Sprite::IsPickup, this);
		_cptRender = std::bind(&UI::Sprite::Render, this);
		_cptGetCoor = std::bind(&UI::Sprite::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptIsPickup);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor);
		_cpt.PushBack(&_panel);

		_cpt.PushBack(&_cptElemData);
	}

};
}

#endif