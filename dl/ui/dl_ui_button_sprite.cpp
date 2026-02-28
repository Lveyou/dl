#include "dl_ui_button_sprite.h"

#ifndef DL_DISABLE_RENDER
#include "render/dl_factory.h"
#include "render/dl_graphics.h"

namespace dl::UI
{

UI::ButtonSprite* ButtonSprite::Clone()
{
	// 注意基类Control复制的正确性
	ButtonSprite* ret = new ButtonSprite(*this);

	for (size_t i = 0; i != _spr.size(); ++i)
	{
		ret->_spr[i] = g_factory->CloneSprite(_spr[i]);
	}

	if (_txtData)
	{
		ret->_txtData = new TextData(*_txtData);
		ret->_txtData->_txt = g_factory->CloneText(_txtData->_txt);
	}
		
	ret->_update_coor();
	return ret;
}

void ButtonSprite::AddText(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset)
{
	if(!_txtData)
		_txtData = new TextData;

	_txtData->_txt = txt;
	_txtData->_hv = Align::CC;
	_txtData->_col[0] = txt->GetColor();
	_txtData->_col[1] = txt->GetColor();
	_txtData->_col[2] = txt->GetColor();
	_txtData->_col[3] = ColorDef::GRAY;
	_txtData->_col[4] = ColorDef::GRAY;
	for (auto& iter : _txtData->_offset)
		iter = {};

	if (mul_col.size() == 1)
	{
		_txtData->_col[0] = mul_col[0];
		_txtData->_col[1] = mul_col[0];
		_txtData->_col[2] = mul_col[0];
	}
	else if (mul_col.size() == 2)
	{
		_txtData->_col[0] = mul_col[0];
		_txtData->_col[1] = mul_col[1];
		_txtData->_col[2] = mul_col[0];
	}
	else if (mul_col.size() >= 3)
	{
		_txtData->_col[0] = mul_col[0];
		_txtData->_col[1] = mul_col[1];
		_txtData->_col[2] = mul_col[2];
		if (mul_col.size() == 4)
		{
			_txtData->_col[3] = mul_col[3];
			_txtData->_col[4] = mul_col[3];
		}
		else if (mul_col.size() == 5)
		{
			_txtData->_col[3] = mul_col[3];
			_txtData->_col[4] = mul_col[4];
		}
		else if(mul_col.size() != 3)
			log_warn0("传入过多的颜色没有意义！");
	}

	for (size_t i = 0; i < mul_offset.size() && i < 5; ++i)
	{
		_txtData->_offset[i] = mul_offset[i];
	}

	_txtData->_txt->GetCoor()->SetParent(_coor);
	_txtData->_txt->SetOrder(Math::OffsetOrder(_spr[0]->GetOrder(), 0, 0, -1));
}

void ButtonSprite::SetString(std::string_view str)
{
	if (!_txtData)
	{
		log_notice0("按钮并没有添加文本，将自动添加文本！");
		AddTextDefault();
	}
	_txtData->_txt->SetString(str);
}

void ButtonSprite::_init(const std::vector<gcSprite>& mul_spr)
{
	for (size_t i = 0; i < (size_t)State::MAX_NUM; ++i)
	{
		if(i < mul_spr.size())
			_spr[i] = mul_spr[i];
	}

	if (!_spr[State::NORMAL])
		_spr[State::NORMAL] = g_factory->CreateSpriteDefault();

	if (!_spr[State::OVER])
		_spr[State::OVER] = g_factory->CloneSprite(_spr[State::NORMAL]);

	if (!_spr[State::DOWN])
		_spr[State::DOWN] = g_factory->CloneSprite(_spr[State::NORMAL]);
		
	if (!_spr[State::DISABLE])
		_spr[State::DISABLE] = g_factory->CloneSprite(_spr[State::NORMAL]);

	if (!_spr[State::DOWN_OVER])
		_spr[State::DOWN_OVER] = g_factory->CloneSprite(_spr[State::DOWN]);

	if (!_spr[State::DOWN_DISABLE])
		_spr[State::DOWN_DISABLE] = g_factory->CloneSprite(_spr[State::DOWN]);


	for (auto& iter : _spr)
		iter->SetUI(true);
	//
	_update_coor();
}

void ButtonSprite::SetSpriteQuad(Button::State state, const Quad& quad)
{
	if (state < Button::State::MAX_NUM)
		_spr[state]->SetQuad(quad);
	else
	{
		for (auto& spr : _spr)
			spr->SetQuad(quad);
	}
	_refresh_element_data();
}

void ButtonSprite::SetSpriteColor(Button::State state, const Color& color)
{
	if (state < Button::State::MAX_NUM)
		_spr[state]->SetColor(color);
	else
	{
		for (auto& spr : _spr)
			spr->SetColor(color);
	}
}

void ButtonSprite::AddTextDefault()
{
	AddText(g_factory->CreateText(),
		{ ColorDef::RED, ColorDef::RED, ColorDef::WHITE },
		{ {}, {0, -1}, {0, 1} });
}

void ButtonSprite::RenderDebug()
{
	/*{
		Position p0 = GetSpriteCurrent()->GetCoor()->GetPosition();
		Position p1 = p0 + GetSpriteCurrent()->GetSize();
		g_gfx->SetCoor(_coor);
		g_gfx->SetColor(createColor(ColorDef::PURPLE, 1.0f));
		g_gfx->Rectangle2D(p0, p1);
	}*/
	if (_txtData)
	{
		Position p0 = _txtData->_txt->GetCoor()->GetPosition();
		Position p1 = p0 + _txtData->_txt->GetSize();
		g_gfx->SetCoor(_coor);
		g_gfx->SetColor(createColor(ColorDef::PURPLE, 1.0f));
		g_gfx->Rectangle2D(p0, p1);
	}
}

}

#endif