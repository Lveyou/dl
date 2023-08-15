#include "dl_ui_sprite.h"

#include "dl_system.h"

namespace dl::UI
{

void Sprite::SetMode(const Size& size, Mode mode)
{
	_size = size;
	_mode = mode;

	Size real_size = Every::Zero(_size) ? g_system->GetWindowSize() : _size;


	switch (_mode)
	{
	case STATIC:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case FILL:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case MOVIE:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	case CUT:
		_spr->SetQuad(createQuad(real_size, false));
		break;
	default:
		break;
	}
	_cptElemData._hv = Align::LT;
	_cptElemData._size = toPosition(real_size);
}

}