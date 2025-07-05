#include "dl_ui_menu.h"

#include "dl_ui_manager.h"

namespace dl::UI
{

	void Menu::_init()
	{
		_panel = g_ui->CreatePanel(); 
		_panel->SetLocator(createLocatorZero());
		_panel->SetAutoRun(false);
		_panel->SetAutoCoor(false);
		_panel->Add(_bgMenu);

		_panel->SetOrderMode(Panel::OrderMode::FORCE);
		// 模板不需要绘制
		_panelMenu->SetAutoRun(false);
		_panelMenu->SetOrderMode(Panel::CUSTOM);
		_panelMenu->SetOrderInParent(-2);
		_panelMenu->SetPickupMode(Panel::E_ELEMENT);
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
		_bgCombox->SetOrder(Math::OffsetOrder(order, 0, 0, -3));
	}

	Menu::~Menu()
	{
		delete _bgCombox;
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

	void Menu::Update()
	{
		// 菜单栏分为点击前、点击后
		_panel->Update();

		_tp._bRenderCombox = false;
		UI::Panel* panel_select = _panel->GetChildSelect();
		if (panel_select)
		{
			UI::Panel* panel_pickup = _panel->GetChildPickup();
			if (panel_pickup && panel_pickup != panel_select)
			{
				panel_pickup->SetSelectAll(true);
				panel_select->SetSelectAll(false);
			}
			Position pos = panel_select->GetPosition();
			pos += _offsetMenu;
			pos[1] += panel_select->GetRect()[3];
			_bgCombox->SetOffset(pos);
			_bgCombox->SetSize({ 400,400 });
			_tp._bRenderCombox = true;
		}
	}

	void Menu::Render()
	{
		if(_tp._bRenderCombox)
			_bgCombox->Render();
	}

	void Menu::RenderDebug()
	{
		_bgCombox->RenderDebug();
	}

}
