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
		// 模板不需要绘制
		_panelMenu->SetAutoRun(false);
		_panelMenu->SetOrderMode(Panel::CUSTOM);
		_panelMenu->SetOrderInParent(-2);
		_panelBtn->SetAutoRun(false);
		_panelBtn->SetOrderMode(Panel::CUSTOM);
		_panelBtn->SetOrderInParent(-4);
	}

	void Menu::Refresh(const MenuData& data)
	{
		for (const MenuTop& top : data._allTop)
		{
			Panel* p = _panelMenu->Clone();
			p->ExSetString(top.GetString());
			p->SetAutoRun(true);
			p->SetName("menu_btn");
			_panel->AddPanel(p);
		}
		SetMenuButtonOffset(_offsetMenu);
		SetMenuBackgroundOffset(_offsetBg);
		SetMenuBackgroundSize(_sizeBg);
		_panel->RefreshOrder();
	}

	void Menu::SetOrder(float order)
	{
		_panel->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		_bgMenu->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		_bgCombo->SetOrder(Math::OffsetOrder(order, 0, 0, -3));
	}

	Menu::~Menu()
	{
		delete _bgCombo;
		g_ui->DeletePanel(_panelMenu);
		g_ui->DeletePanel(_panelBtn);
	}

	void Menu::SetMenuButtonOffset(const Position& offset)
	{
		_offsetMenu = offset;
		_locMenu.Reset();
		size_t i = 0;
		for (Panel* panel : _panel->GetChildAll())
		{
			if (panel->GetName() == "menu_btn")
			{
				panel->SetPosPixel(_offsetMenu + _locMenu.Get(i++));
			}
		}
	}

	void Menu::SetMenuBackgroundOffset(const Position& offset)
	{
		_offsetBg = offset;
		_bgMenu->SetOffset(_offsetBg);
	}

	void Menu::SetMenuBackgroundSize(const Position& size)
	{
		_sizeBg = size;
		if (Every::Zero(_sizeBg))
			_bgMenu->SetSize(_locMenu.GetSize());
		else
		{
			_bgMenu->SetSize(_sizeBg);
		}
	}

}
