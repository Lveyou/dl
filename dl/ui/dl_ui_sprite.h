/**
* @file		DND.UI.Sprite.ixx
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
#include "misc/dl_component.h"

namespace dl::UI
{

//! ui精灵
class Sprite
{
public:
	enum class Mode
	{
		STATIC,		//!< 静止不变
		FILL,		//!< 拉伸填充 
		RATIO_W,	//!< 比例填充 宽优先
		RATIO_H,	//!< 比例填充 高优先
		RATIO_ALL,	//!< 比例填充 全显示
		RATIO_FULL, //!< 比例填充 不留空白
	};

	/**
	* @brief 创建ui精灵
	* @param[in] spr 精灵
	* @param[in] size 显示大小（会舍弃锚点信息）
	* @param[in] mode 模式
	* @note size为0表示窗口大小
	*/
	static Sprite* Create(gcSprite spr, const Position& size, Mode mode)
	{
		Sprite* ret = new Sprite; 
		if (!spr->IsOwnCoor())
		{
			Coor* coor = Coor::Create(spr->GetCoor());
			spr->SetCoor(coor, true);
		}
		ret->_spr = spr;
		ret->SetMode(size, mode);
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
		return Create(spr, spr->GetSize(), Mode::STATIC);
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

	Coor* GetCoor() { return _spr->GetCoor(); }
	gcSprite GetSprite() { return _spr; }

	void SetMode(const Position& size, Mode mode);

	Mode GetMode() { return _mode; }
	Position GetSize() { return _size; }

	void SetElementData(const Align::Direction2& hv);
	void SetEDOrderOffset(int order_offset);

	Components* GetCpt() { return &_cpt; }
private:
	Sprite():
		_cpt{this}
	{
		_init_cpt();
	}

	gcSprite _spr;
	Position _size;
	Mode _mode;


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

		_cpt.PushBack(&_cptElemData);
	}

};
}

#endif