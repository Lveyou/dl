#include "dl_component_use.h"
#include "io/dl_input.h"

namespace dl
{
namespace Cpt
{
	void Drag::Update(Coor* coor, bool is_pickup)
	{
		_posMove = {};
		if (_state == 0)
		{
			if (g_input->KeyDown(MouseCode::LEFT))
			{
				if (is_pickup)
				{
					_state = 1;
					_posClick = coor->WorldToThis(toPosition(g_input->GetCursorPosition()));
				}
			}
		}
		else
		{
			if (g_input->KeyUp(MouseCode::LEFT))
			{
				_state = 0;
			}
			else
			{
				Position pos = coor->WorldToThis(toPosition(g_input->GetCursorPosition()));
				_posMove = pos - _posClick;
				coor->DtPosition(_posMove);
			}
		}
	}
}
}

