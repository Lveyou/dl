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
		g_ui->SetPanelParent(_panelMenu, _panel);
		g_ui->SetPanelParent(_panelBtn, _panel);
	}

}
