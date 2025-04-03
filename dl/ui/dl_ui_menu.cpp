#include "dl_ui_menu.h"

#include "dl_ui_manager.h"

namespace dl::UI
{

	void Menu::_init()
	{
		_panel = g_ui->CreatePanel(); 
		_panel->SetAutoRun(false);
		_panel->SetAutoCoor(false);
		_panel->Add(_bgMenu);


		_panel->Add(_bgCombo);
	}

	void Menu::Refresh(const MenuData& data)
	{
		_locMenu.Reset();
		size_t i = 0;
		for (const MenuTop& top : data._allTop)
		{
			Panel* p = _panelMenu->Clone();
			p->ExSetString(top.GetString());
			p->SetPosPixel(_locMenu.Get(i++));
			_panel->AddPanel(p);
		}
		_bgMenu->SetSize(_locMenu.GetSize());
		_panel->RefreshOrder();
	}

}
