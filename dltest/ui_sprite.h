#pragma once

#include <dl_ui.h>
#include <dl_type.h>
using namespace dl;

class UISprite : public Scene
{
public:
	UISprite()
	{
		UI::Panel *panel = CreatePanel("root");
		panel->SetPosScale({0.0f, 0.0f});
		panel->SetPosPixel(POS_CONTENT);
		panel->SetLocator(createLocatorX(200, 3, 100));

		{
			gcSprite spr = g_factory->CreateSprite("panda");

			spr->SetQuad(Every::Mul(spr->GetQuad(), 0.25f));
			UI::Sprite *ui_spr = UI::Sprite::Create(spr);
			panel->Add(ui_spr);
		}

		UI::Panel *panel_menu = CreatePanel("menu");
		panel_menu->SetLocator(createLocatorX(128, 4));
		g_ui->SetPanelParent(panel_menu, panel);
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("基础控制");
			panel_menu->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("层级嵌套");
			panel_menu->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("性能测试");
			panel_menu->Add(btn);
		}

		//
		UI::Panel *panel_base = CreatePanel("base");
		panel_base->SetPosPixel({0, 465});
		panel_base->SetLocator(createLocatorY(64, 2));
		g_ui->SetPanelParent(panel_base, panel_menu);
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Position-");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Position+");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Scale-");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Scale+");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Rotate-");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Rotate+");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Alpha-");
			panel_base->Add(btn);
		}
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString("Alpha+");
			panel_base->Add(btn);
		}
	}
};