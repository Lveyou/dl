#include "dl_ui_menu.h"

#include "dl_ui_manager.h"

namespace dl::UI
{

	void Menu::_init()
	{
		_panel = g_ui->CreatePanel(); 
		_panel->SetLocator(createLocatorNone());
		_panel->SetAutoRun(false);
		_panel->SetAutoCoor(false);
		_panel->Add(_bgMenu);

		_panel->SetOrderMode(Panel::OrderMode::FORCE);
		_panelMenu->SetAutoRun(false);
		_panelBtn->SetAutoRun(false);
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
			p->SetAutoRun(true);
			_panel->AddPanel(p);
		}
		_bgMenu->SetSize(_locMenu.GetSize());
		_panel->RefreshOrder();
	}

}
