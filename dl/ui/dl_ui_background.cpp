#include "dl_ui_background.h"
#ifndef DL_DISABLE_RENDER
namespace dl::UI
{
	dl::Size Background::GetSize()
	{
		Size size;
		switch (_ui._type)
		{
		case Type::SPRITE:
			size = toSizeNeg2Zero(_ui._spr->GetSize());
			break;
		case Type::SPRITE9:
			size = _ui._spr9->GetSize();
			break;
		default:
			break;
		}
		return toSizeNeg2Zero(toPoint(size) + _extraSize);
	}

	void Background::SetSize(const Size& size)
	{
		switch (_ui._type)
		{
		case Type::SPRITE:
			_ui._spr->SetQuad(createQuad(size, false));
			break;
		case Type::SPRITE9:
			_ui._spr9->SetRect(createRect(size));
			break;
		default:
			break;
		}
	}
}
#endif
