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

			_make_child_list(top._allNode, p, "");
		}
		SetMenuButtonOffset(_offsetMenu);
		SetMenuBackgroundOffset(_offsetBg);
		SetMenuBackgroundSize(_sizeBg);
		_panel->RefreshOrder();
	}

	void Menu::_make_child_list(const std::vector<MenuNode>& vec,
		Panel* parent, const std::string& name_perfix)
	{
		Panel* p_list = g_ui->CreatePanel(parent);
		p_list->SetPosPixel(_bgCombox->GetOffset());
		Locator loc = _locButton;
		size_t i = 0;
		for (const MenuNode& node : vec)
		{
			switch (node._type)
			{
			case MenuNodeType::NORMAL:
			{
				Panel* p = _panelBtn->Clone();
				p->ExSetString(node._str);
				p->SetAutoRun(true);
				p->SetName("btn");
				p->SetPosPixel(loc.Get(i));
				p_list->AddPanel(p);
				_tp._allButton.push_back(p);
			}
			break;
			case MenuNodeType::SWITCH:
			{
				Panel* p = _panelBtn->Clone();
				p->ExSetString(node._str);
				p->SetAutoRun(true);
				p->SetName("btn");
				p->SetPosPixel(loc.Get(i));
				p_list->AddPanel(p);
			}
			break;
			case MenuNodeType::DIR:
			{
				Panel* p = _panelBtn->Clone();
				p->ExSetString(node._str);
				p->SetAutoRun(true);
				p->SetName("btn");
				p->SetPosPixel(loc.Get(i));
				p_list->AddPanel(p);
				_make_child_list(node._allNode, p);
			}
			break;
			case MenuNodeType::GROUP:
			{
				Panel* p = _panelBtn->Clone();
				p->ExSetString("-------------------------");
				p->SetAutoRun(true);
				p->SetName("group_btn");
				p->SetPosPixel(loc.Get(i));
				p_list->AddPanel(p);
				_make_child_list(node._allNode, p);
			}
			break;
			}
			++i;
		}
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
		if (_tp._bRenderCombox)
		{
			_bgCombox->Render();
		}
	}

	void Menu::RenderDebug()
	{
		_bgCombox->RenderDebug();
	}

	std::string Menu::GetClick()
	{
		for (auto& iter : _tp._allButton)
		{
			if (iter->GetClickIndex() != -1)
				return iter->GetName();
		}
		return {};
	}

}
