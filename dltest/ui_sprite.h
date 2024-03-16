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
			_sprPanda = ui_spr;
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
		_panelMenu = panel_menu;

		//
		UI::Panel *panel_base = CreatePanel("base");
		panel_base->SetAutoRun(false);
		panel_base->SetPosPixel({0, 320});
		panel_base->SetLocator(createLocatorY(32, 2, 64));
		g_ui->SetPanelParent(panel_base, panel_menu);

		std::array vec_control = {"X+", "X-", "Y+", "Y-", "S+", "S-", "R+", "R-", "A+", "A-"};

		for (auto &iter : vec_control)
		{
			UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::NORMAL);
			btn->SetString(iter);
			panel_base->Add(btn);
		}
		_panelBase = panel_base;
	}

	virtual void Update() override
	{
		size_t index = _panelMenu->GetSelectIndex();
		if (index == 0)
			_update_base();
		else if (index == 1)
			_udpate_link();
		else if (index == 2)
			_update_performance();
	}

private:
	UI::Sprite *_sprPanda;
	UI::Panel *_panelMenu;
	UI::Panel *_panelBase;
	UI::Panel *_panelLink;
	UI::Panel *_panelPerformance;

	void _update_base()
	{
		_panelBase->Update();
		size_t i = _panelBase->GetDownIndex();
		Float speed = 100 * g_time->GetDelta();
		Float speed_scale = 1.0_f * g_time->GetDelta();
		Float speed_rotate = (Float)Math::PI(1) * g_time->GetDelta();
		Float speed_alpha = 0.2_f * g_time->GetDelta();
		if (i == 0)
			_sprPanda->GetCoor()->DtPosition({speed, 0});
		else if (i == 1)
			_sprPanda->GetCoor()->DtPosition({-speed, 0});
		else if (i == 2)
			_sprPanda->GetCoor()->DtPosition({0, speed});
		else if (i == 3)
			_sprPanda->GetCoor()->DtPosition({0, -speed});
		else if (i == 4)
			_sprPanda->GetCoor()->DtScale(speed_scale);
		else if (i == 5)
			_sprPanda->GetCoor()->DtScale(-speed_scale);
		else if (i == 6)
			_sprPanda->GetCoor()->DtRotate(speed_rotate);
		else if (i == 7)
			_sprPanda->GetCoor()->DtRotate(-speed_rotate);
		else if (i == 8)
			_sprPanda->GetSprite()->SetColor(_sprPanda->GetSprite()->GetColor() + Color{0, 0, 0, speed_alpha});
		else if (i == 9)
			_sprPanda->GetSprite()->SetColor(_sprPanda->GetSprite()->GetColor() + Color{0, 0, 0, -speed_alpha});
		//SetVisibleOnly(_panelBase);
	}
	void _udpate_link()
	{
		//SetVisibleOnly(_panelLink);
	}
	void _update_performance()
	{
		//SetVisibleOnly(_panelPerformance);
	}
};