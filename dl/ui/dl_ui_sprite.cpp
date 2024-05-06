#include "dl_ui_sprite.h"

#ifndef DL_DISABLE_RENDER
#include "system/dl_system.h"

namespace dl::UI
{

void Sprite::SetMode(const Position& size, Mode mode)
{
	_size = size;
	_mode = mode;

	Position real_size = Every::Zero(_size) ? toPosition(g_system->GetWindowSize()) : _size;


	switch (_mode)
	{
	case Mode::STATIC:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case Mode::FILL:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case Mode::RATIO_W:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case Mode::RATIO_H:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case Mode::RATIO_ALL:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case Mode::RATIO_FULL:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	default:
		break;
	}
	_cptElemData._hv = Align::LT;
	_cptElemData._size = real_size;
}

void Sprite::SetElementData(const Align::Direction2& hv)
{
	_cptElemData._size = _size;
	_cptElemData._anchor = {};
	_cptElemData._hv = hv;

	//在组内则更新位置
	//if (_panel)
	//	_panel->OnChangeElementData(&_cpt);
}

void Sprite::SetEDOrderOffset(int order_offset)
{
	_cptElemData._orderOffset = order_offset;
}

}

#endif