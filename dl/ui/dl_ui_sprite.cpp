#include "dl_ui_sprite.h"

#include "system/dl_system.h"

namespace dl::UI
{

void Sprite::SetMode(const Size& size, Mode mode)
{
	_size = size;
	_mode = mode;

	Size real_size = Every::Zero(_size) ? g_system->GetWindowSize() : _size;


	switch (_mode)
	{
	case Mode::STATIC:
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
	_cptElemData._size = toPosition(real_size);
}

}