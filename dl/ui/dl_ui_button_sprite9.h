/**
* @file		dl_ui_button_sprite9.h
* @brief	九图精灵按钮
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-18
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "ui/dl_ui_button_base.h"
#include "render/dl_sprite9.h"
#include "render/dl_text.h"

namespace dl::UI
{

//! 精灵按钮
class ButtonSprite9 : public Button
{
public:
	/**
	* @brief 精灵组成的按钮
	* @param[in] mul_spr 多个精灵，浅拷贝
	* @note 最多五个精灵，普通、经过、按下、禁用（普通）、禁用（按下）
	* 最少3个，缺少的禁用状态叠加灰度，4个时用一样的禁用状态。
	* 可以额外拥有文本
	*/
	static ButtonSprite9* Create(const std::vector<Sprite9*>& mul_spr)
	{
		ButtonSprite9* ret = new ButtonSprite9;
		ret->_init(mul_spr);
		ret->SetOrder(Z_DEFAULT_UI);
		ret->_refresh_element_data();
		return ret;
	}

    virtual ButtonSprite9* Clone() override;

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

	void SetSize(const Position& size)
	{
		SetSpriteRect(Button::State::MAX_NUM, createRect(size));
	}
	/**
	* @brief 设置精灵quad
	* @param[in] state 状态，传入MAX_NUM表示所有
	* @param[in] quad 大小
	* @note 会拉伸图像
	*/
	void SetSpriteRect(Button::State state, const Rect& rect);
	/**
	* @brief 设置精灵颜色
	* @param[in] state 状态，传入MAX_NUM表示所有
	* @param[in] quad 大小
	* @note 会拉伸图像
	*/
	void SetSpriteColor(Button::State state, const Color& color);

	//! 设置精灵大小跟随文本
	void SetSpriteSizeWithText(bool with, const Position& extra_size);

	Sprite9* GetSpriteCurrent() { return _spr[GetState()]; }

	virtual bool IsPickup() override
	{
		return _spr[GetState()]->IsPickup();
	}
	virtual void SetOrder(float order) override
	{
		for (auto& spr : _spr)
			spr->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		if(_txtData)
			_txtData->_txt->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
	}
	virtual Position GetSize() override { return toPosition(_spr[GetState()]->GetSize()); }
	virtual Position GetAnchor() override { return _spr[GetState()]->GetAnchor(); }
	virtual void RenderDebug() override;

	~ButtonSprite9()
	{
		delete _txtData;
		for (auto& iter : _spr)
			delete iter;
	}
private:
	ButtonSprite9() :
		_spr{},
		_txtData{ nullptr },
		_bSizeWithText{ false },
		_extraSize{}
	{
		_init_cpt_1();
	}

	void _init_cpt_1()
	{
		_cptSetSize = std::bind(&ButtonSprite9::SetSize, this, std::placeholders::_1);
		GetCpt()->PushBack(&_cptSetSize);
	}

	void _init(const std::vector<Sprite9*>& mul_spr);

	ArrayEnum<Sprite9*, Button::State::MAX_NUM> _spr;
	
	struct TextData
	{
		gcText _txt;
		Align::Direction2 _hv;// 在按钮的位置
		ArrayEnum<Color, Button::State::MAX_NUM> _col;
		ArrayEnum<Position, Button::State::MAX_NUM> _offset;
	};
	TextData* _txtData;
	bool _bSizeWithText;
	Position _extraSize;


	Cpt::SetSize _cptSetSize;

	virtual void UpdateChild(State state_pre, State state) override
	{
		if (_txtData)
		{
			size_t index = GetIndex(state);
			_txtData->_txt->SetColor(_txtData->_col[index]);
			_txtData->_txt->GetCoor()->SetPosition(
				_txtData->_offset[index]
				+ Size2Anchor(toPosition(_spr[index]->GetSize()), toPosition(_txtData->_txt->GetSize()), _txtData->_hv));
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
			iter->GetCoor()->SetParent(_coor);
		}
		if(_txtData)
			_txtData->_txt->GetCoor()->SetParent(_coor);
	}

	void _refresh_size()
	{
		if (_bSizeWithText)
		{
			SetSpriteRect(Button::State::MAX_NUM, 
				createRect(_extraSize + _txtData->_txt->GetSize()));
		}
	}
};

}

#endif