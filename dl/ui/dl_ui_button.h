/**
* @file		DND.UI.Button.ixx
* @brief	基于Control的Button实例
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-09
*
* @note		
*/
#pragma once

#include "ui/dl_ui_button_base.h"

namespace dl::UI
{

//! 精灵按钮（注意精灵没有Coor）
class ButtonSprite : public ButtonBase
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
		ret->_create(mul_spr);
		ret->SetOrder(Z_DEFAULT_UI);
		return ret;
	}

	ButtonSprite* Clone();
	/**
	* @brief 添加文本属性
	* @param[in] txt 文本
	* @param[in] mul_col 5种状态颜色
	* @param[in] mul_offset 5种状态的文本偏移
	*/
	void AddText(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset);

	void SetString(std::string_view str)
	{
		if (!_txtData)
		{
			log_warn0("按钮并没有添加文本，将自动添加文本！");
			gcText txt = g_factory->CreateText();
			AddText(txt, 
				{ColorDef::RED, ColorDef::RED, ColorDef::WHITE}, 
				{ {}, {0, -1}, {0, 1} });
		}
		_txtData->_txt->SetString(str);
	}


	virtual bool IsPickup() override
	{
		return _spr[GetState()]->IsPickup();
	}
	virtual void SetOrder(float order) override
	{
		for(auto& spr : _spr)
			spr->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		for (auto& spr : _sprDisable)
			spr->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		if(_txtData)
			_txtData->_txt->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
	}
	virtual Position GetSize() override { return _spr[GetState()]->GetSize(); }
	virtual Position GetAnchor() override { return _spr[GetState()]->GetAnchor(); }

	~ButtonSprite()
	{
		delete _txtData;
	}
private:
	ButtonSprite() :_txtData{ nullptr } {}

	void _create(const std::vector<gcSprite>& mul_spr)
	{
		for (size_t i = 0; i < 3; ++i)
		{
			_spr[i] = mul_spr.size() > i ? mul_spr[i] : g_factory->CreateSpriteDefault();
		}
		if (mul_spr.size() <= 3)
		{//灰度叠加禁用效果
			if (mul_spr.size() < 3)
				log_err0("精灵按钮至少需要3个精灵！");
			_sprDisable[0] = g_factory->CloneSprite(mul_spr[0]);
			_sprDisable[1] = g_factory->CloneSprite(mul_spr[2]);
			_sprDisable[0]->SetColor(ColorDef::DISABLE);
			_sprDisable[1]->SetColor(ColorDef::DISABLE);
		}
		if (mul_spr.size() == 4)
		{//用一样的禁用状态
			_sprDisable[0] = mul_spr[3];
			_sprDisable[1] = g_factory->CloneSprite(mul_spr[3]);
		}
		else if (mul_spr.size() >= 5)
		{//2个禁用状态
			if (mul_spr.size() > 5)
				log_warn0("传入超过5个精灵没有意义！");
			_sprDisable[0] = mul_spr[3];
			_sprDisable[1] = mul_spr[4];
		}

		//
		_update_coor();
	}

	ArrayEnum<gcSprite, ButtonBase::State::MAX_NUM> _spr;
	std::array<gcSprite, 2> _sprDisable;
	
	struct TextData
	{
		gcText _txt;
		std::array<Color, 5> _col;
		std::array<Position, 5> _offset;
	};
	TextData* _txtData;

	void UpdateChild(State state_pre, State state)
	{
		if (_txtData)
		{
			size_t index = GetIndex(state);
			_txtData->_txt->SetColor(_txtData->_col[index]);
			_txtData->_txt->SetCenter(_txtData->_offset[index]);
		}
	}
	void RenderChild(State state_pre, State state)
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