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
			panel_menu->Add(btn->GetCpt());
		}
		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("线（line）");
			panel_menu->Add(btn->GetCpt());
		}
	}

	void Update()
	{
		_panel->Update();
	}
	void Render()
	{
		_panel->Render();

		//todo coor为空时
		g_gfx->SetCoor(nullptr);
		g_gfx->Dot({100, 100});
	}
private:
	UI::Panel* _panel;
};