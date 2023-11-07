#pragma once

#include <dl_ui.h>
using namespace dl;

class UIGfx
{
public:
	UIGfx()
	{
		_panel = g_ui->CreatePanel();
		_panel->SetPosScale({ 0.0f, 0.0f });
		_panel->SetPosPixel(POS_CONTENT);
		_panel->SetAutoRun(false);

		UI::Panel* panel_menu = g_ui->CreatePanel();
		panel_menu->SetLocator(createLocatorX(128));
		g_ui->SetPanelParent(panel_menu, _panel);
		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("点（dot）");
			panel_menu->Add(btn);
		}
		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("线（line）");
			panel_menu->Add(btn);
		}
		_panelMenu = panel_menu;
	}

	void Update()
	{
		_panel->Update();
	}
	void Render()
	{
		_panel->Render();

		std::size_t i = _panelMenu->GetSelectIndex();
		if (i == 0)
		{
			g_gfx->Dot({ 100, 100 });
		}
		else if (i == 1)
		{
			g_gfx->Line({ 100, 100 }, { 200, 200 });
		}
		
	}
private:
	UI::Panel* _panel;
	UI::Panel* _panelMenu;
};