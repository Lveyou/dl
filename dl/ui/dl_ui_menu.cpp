#include "dl_ui_menu.h"

#ifndef DL_DISABLE_RENDER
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

	void Menu::SetOrder(float order)
	{
		_panel->SetOrder(Math::OffsetOrder(order, 0, 0, 0));
		_bgMenu->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		//_bgCombox->SetOrder(Math::OffsetOrder(order, 0, 0, -3));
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

	// 取消显示列表
	inline void MenuListCancelShow(Panel*& p)
	{
		Panel* panel_list = p->GetChild(0);
		panel_list->SetAutoRun(false);
		p = nullptr;
	}

	void Menu::Update()
	{
		UI::Panel* panel_select_pre = _panel->GetChildSelect();

		// 菜单栏分为点击前、点击后
		_panel->Update();

		_tp._bRenderCombox = false;
		UI::Panel* panel_select = _panel->GetChildSelect();
		if (panel_select)
		{
			UI::Panel* panel_pickup = _panel->GetChildPickup();
			if (panel_pickup)
			{
				if (panel_pickup != panel_select)
				{
					// 切换
					panel_pickup->SetSelectAll(true);
					panel_select->SetSelectAll(false);
					MenuListCancelShow(panel_select);
					panel_select = panel_pickup;
				}
				else if(panel_pickup == panel_select_pre)
				{
					// 点击自己
					if (g_input->KeyUp(MouseCode::LEFT))
					{
						_panel->SetChildSelect(nullptr);
						MenuListCancelShow(panel_select);
					}
				}
			}
			else
			{
				// 点击外部
				/*if (g_input->KeyDown(MouseCode::LEFT))
				{
					_panel->SetChildSelect(nullptr);
					MenuListCancelShow(panel_select);
				}*/
			}

			if (panel_select)
			{
				if (panel_select != panel_select_pre)
				{
					Panel* panel_list = panel_select->GetChild(0);
					// 列表大小计算
					Position size_list = Align::GetSize(panel_list->GetRect());
					size_list.h = _locButton.GetDy() * panel_list->GetChildNum();

					// 显示列表
					panel_list->SetAutoRun(true);
					panel_list->SetPosPixel(_offsetList);
					// 设置子按钮大小
					for (auto& iter : panel_list->GetChildAll())
					{
						iter->SetSize({ size_list.w - 1, _locButton.GetDy() - 1 });
					}


					// 刷新下拉框
					/*Position offset = panel_select->GetPosition();
					_bgCombox->SetOffset(offset + _offsetListBg);
					_bgCombox->SetSize(size_list + _sizeListBg);*/
				}
				_tp._bRenderCombox = true;
			}
		}
	}

	void Menu::Render()
	{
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

			_make_child_list(top._allNode, p, top._str);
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
		p_list->SetName("menu_list");
		p_list->SetAutoRun(false);
		p_list->SetPosPixel(_bgCombox->GetOffset());
		UI::Background* bg_combox = _bgCombox->Clone();
		p_list->Add(bg_combox);
		Locator loc = _locButton;
		size_t i = 0;
		for (const MenuNode& node : vec)
		{
			std::string name = fmt::format("{}.{}", name_perfix, node._str);
			Panel* p = _panelBtn->Clone();
			p->ExSetString(node._str);
			p->SetAutoRun(true);
			p->SetName(name);
			p->SetPosPixel(loc.Get(i));
			p_list->AddPanel(p);

			switch (node._type)
			{
			case MenuNodeType::NORMAL:
			{
				_tp._allButton.push_back(p);
			}
			break;
			case MenuNodeType::SWITCH:
			{
			}
			break;
			case MenuNodeType::DIR:
			{
				_make_child_list(node._allNode, p, name_perfix);
			}
			break;
			case MenuNodeType::GROUP:
			{
				// 添加分隔符后，直接展开
				p->ExSetString("-------------------------");

				std::string name_perfix1 = fmt::format("{}.{}", name_perfix, node._str);
				for (const MenuNode& node : node._allNode)
				{
					++i;
					std::string name = fmt::format("{}.{}", name_perfix1, node._str);
					Panel* p = _panelBtn->Clone();
					p->ExSetString(node._str);
					p->SetAutoRun(true);
					p->SetName(name);
					p->SetPosPixel(loc.Get(i));
					p_list->AddPanel(p);
					_tp._allButton.push_back(p);
				}
			}
			break;
			}
			++i;
		}
		// 列表大小计算
		Position size_list = Align::GetSize(p_list->GetRect());
		size_list.h = _locButton.GetDy() * p_list->GetChildNum();
		bg_combox->SetSize(size_list + _offsetListBg);
	}

	void Menu::RenderDebug()
	{
		//_bgCombox->RenderDebug();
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

	void Menu::SetListOffset(const Position& offset)
	{
		_offsetList = offset;
	}

	void Menu::SetListBgOffset(const Position& offset, const Position& extra_size)
	{
		_offsetListBg = offset;
		_sizeListBg = extra_size;
		
	}

}
#endif