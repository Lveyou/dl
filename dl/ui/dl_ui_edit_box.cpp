#include "dl_ui_edit_box.h"

namespace dl::UI
{

	void EditBox::_init()
	{
		_txt = g_factory->CreateTextDefault();

		_panel->SetAutoRun(false);
		_panel->SetAutoCoor(false);
		_txt->GetCoor()->SetParent(_panel->GetCoor());
		
		SetOrder(Z_DEFAULT_UI);

		_col = ColorDef::WHITE;
		_colTip = ColorDef::GRAY;
		_strTip = "在这里输入内容……";
	}

}

