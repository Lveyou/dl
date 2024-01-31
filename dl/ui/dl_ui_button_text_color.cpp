#include "dl_ui_button_text_color.h"

#ifndef DL_DISABLE_RENDER
#include "render/dl_factory.h"

namespace dl::UI
{

dl::UI::ButtonTextColor* ButtonTextColor::Clone()
{
	ButtonTextColor* ret = new ButtonTextColor(*this);
	ret->_txt = g_factory->CloneText(_txt);
	ret->_update_coor();
	return ret;
}

void ButtonTextColor::_create(gcText txt, const std::vector<Color>& mul_col, const std::vector<Position>& mul_offset)
{
	_txt = txt;
	
	Each::Copy(_col, mul_col);
	Each::Copy(_offset, mul_offset);

	_update_coor();
}

}

#endif