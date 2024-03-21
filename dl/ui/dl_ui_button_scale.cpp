#include "dl_ui_button_scale.h"

#ifndef DL_DISABLE_RENDER
#include "dl_ui_manager.h"
#include "system/dl_time.h"

namespace dl::UI
{

ButtonScale* ButtonScale::Create(Panel* panel, float min, float max, float dt)
{
	ButtonScale* ret = new ButtonScale;
	ret->_panel = panel;
	ret->_min = min;
	ret->_max = max;
	ret->_dt = dt;
	ret->_init();
	ret->SetOrder(Z_DEFAULT_UI);
	ret->_refresh_element_data();
	return ret;
}

ButtonScale* ButtonScale::Clone()
{
	ButtonScale* ret = new ButtonScale(*this);
	ret->_panel = _panel->Clone();
	ret->_update_coor();
	return ret;
}
ButtonScale::~ButtonScale()
{
	g_ui->DeletePanel(_panel);
}

void ButtonScale::UpdateChild(State state_pre, State state)
{
	FloatTime dt = g_time->GetDelta();
	//switch (state)
	//{
	//	/*case Control::CHOOSE:
	//		_spr->SetColor(Color::GREEN);
	//		break;
	//	case Control::DISABLE:
	//		_spr->SetColor(Color::GRAY);
	//		break;
	switch (state)
	{
	case dl::UI::Button::State::NORMAL:
		_cur -= _dt * dt;
		break;
	case dl::UI::Button::State::OVER:
		_cur += _dt * dt;
		break;
	case dl::UI::Button::State::DOWN:
		_cur = _min;
		break;
	case dl::UI::Button::State::MAX_NUM:
	default:
		assert(0);
		break;
	}
	_cur = std::clamp(_cur, _min, _max);

	_panel->GetCoor()->SetScale(_cur);
	_panel->Update();
}

}

#endif