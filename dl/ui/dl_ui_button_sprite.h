/**
* @file		dl_ui_button_sprite.h
* @brief	精灵按钮
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-09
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

//! 精灵按钮（注意精灵没有Coor）
class ButtonSprite : public Button
{
public:
	/**
	* @brief 精灵组成的按钮
	* @param[in] mul_spr 多个精灵，浅拷贝
	* @note 最多五个精灵，普通、经过、按下、禁用（普通）、禁用（按下）
	* 最少3个，缺少的禁用状态叠加灰度，4个时用一样的禁用状态。
	* 可以额外拥有文本
	*/
	static ButtonSprite* Create(const std::vector<gcSprite>& mul_spr)
	{
		ButtonSprite* ret = new ButtonSprite;
		ret->_init(mul_spr);
		ret->SetOrder(Z_DEFAULT_UI);
		ret->_refresh_element_data();
		return ret;
	}

    virtual ButtonSprite* Clone() override;

	std::string GetString()
	{
		if (!_txtData)
		{
			return {};
		}
		return _txtData->_txt->GetString();
	}
	/**
	* @brief 添加文本属性
	* @param[in] txt 文本
	* @param[in] mul_col 5种状态颜色
	* @param[in] mul_offset 5种状态的文本偏移
	*/
	void AddText(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset);
	void AddTextDefault();

	void SetString(std::string_view str);
	void SetTextAlign(const Align::Direction2& hv)
	{
		if (_txtData)
			_txtData->_hv = hv;
	}

	/**
	* @brief 设置精灵quad
	* @param[in] state 状态，传入MAX_NUM表示所有
	* @param[in] quad 大小
	* @note 会拉伸图像
	*/
	void SetSpriteQuad(Button::State state, const Quad& quad);
	/**
	* @brief 设置精灵颜色
	* @param[in] state 状态，传入MAX_NUM表示所有
	* @param[in] quad 大小
	* @note 会拉伸图像
	*/
	void SetSpriteColor(Button::State state, const Color& color);

	gcSprite GetSpriteCurrent() { return _spr[GetState()]; }

	virtual bool IsPickup() override
	{
		return _spr[GetState()]->IsPickup();
	}
	virtual void SetOrder(float order) override
	{
		for (auto& spr : _spr)
			spr->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		for (auto& spr : _sprDisable)
			spr->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		if(_txtData)
			_txtData->_txt->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
	}
	virtual Position GetSize() override { return _spr[GetState()]->GetSize(); }
	virtual Position GetAnchor() override { return _spr[GetState()]->GetAnchor(); }
	virtual void RenderDebug() override;

	~ButtonSprite()
	{
		delete _txtData;
	}
private:
	ButtonSprite() :_txtData{ nullptr } {}

	void _init(const std::vector<gcSprite>& mul_spr);

	ArrayEnum<gcSprite, Button::State::MAX_NUM> _spr;
	std::array<gcSprite, 2> _sprDisable;
	
	struct TextData
	{
		gcText _txt;
		Align::Direction2 _hv;// 在按钮的位置
		std::array<Color, 5> _col;
		std::array<Position, 5> _offset;
	};
	TextData* _txtData;

	virtual void UpdateChild(State state_pre, State state) override
	{
		if (_txtData)
		{
			size_t index = GetIndex(state);
			_txtData->_txt->SetColor(_txtData->_col[index]);
			_txtData->_txt->GetCoor()->SetPosition(
				_txtData->_offset[index]
				+ Size2Anchor(_spr[index]->GetSize(), toPosition(_txtData->_txt->GetSize()), _txtData->_hv));
		}
	}
	virtual void RenderChild(State state_pre, State state) override
	{
		_spr[state]->Render();
		if (_txtData)
			_txtData->_txt->Render();
	}

	void _update_coor()
	{
		for (auto& iter : _spr)
		{
			iter->SetCoor(_coor);
		}
		_sprDisable[0]->SetCoor(_coor);
		_sprDisable[1]->SetCoor(_coor);
		if(_txtData)
			_txtData->_txt->GetCoor()->SetParent(_coor);
	}
};

}

#endif