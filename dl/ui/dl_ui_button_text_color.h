/**
* @file		dl_ui_button_text_color.h
* @brief	文本变色按钮
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-21
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "ui/dl_ui_button_base.h"
#include "render/dl_sprite.h"
#include "render/dl_text.h"

namespace dl::UI
{

//! 文本变色按钮
class ButtonTextColor : public Button
{
public:
	/**
	* @brief 文本按钮，可变色
	* @param[in] txt 文本
	* @param[in] mul_col 颜色
	* @param[in] mul_offset 偏移
	*/
	static ButtonTextColor* Create(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset)
	{
		ButtonTextColor* ret = new ButtonTextColor;
		ret->_create(txt, mul_col, mul_offset);
		ret->SetOrder(Z_DEFAULT_UI);
		return ret;
	}

    virtual ButtonTextColor* Clone() override;

	void SetString(std::string_view str)
	{
		_txt->SetString(str);
	}


	virtual bool IsPickup() override
	{
		return _txt->IsPickup();
	}
	virtual void SetOrder(float order) override
	{
		_txt->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
	}
	virtual Position GetSize() override { return toPosition(_txt->GetSize()); }
	virtual Position GetAnchor() override { return {}; }
	virtual void RenderDebug() override {}

	~ButtonTextColor()
	{
		
	}
private:
	ButtonTextColor():
		_col{ColorDef::WHITE, ColorDef::GREEN, ColorDef::BLUE, ColorDef::GRAY, ColorDef::GRAY },
		_offset{}
	{}

	void _create(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset);

	gcText _txt;
	std::array<Color, 5> _col;
	std::array<Position, 5> _offset;

    virtual void UpdateChild(State state_pre, State state) override
	{
		size_t index = GetIndex(state);
		_txt->SetColor(_col[index]);
		_txt->SetCenter(_offset[index]);
	}
    virtual void RenderChild(State state_pre, State state) override
	{
		_txt->Render();
	}

	void _update_coor()
	{
		_txt->GetCoor()->SetParent(_coor);
	}
};

}

#endif