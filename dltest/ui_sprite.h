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

		_sprPanda = g_factory->CreateSprite("panda");
		QuadParam p;
		p._exAnchor = "center";
		p._exScale = 0.25f;
		_sprPanda->SetQuad(p);
		_sprPanda->SetOrder(0.5f);
		_sprPanda->CreateCoor();
		_sprPanda->GetCoor()->SetParent(panel_menu->GetCoorRef());
		_sprPanda->GetCoor()->SetPosition({233, 177});

		//
		{
			UI::Panel *panel = CreatePanel("perormance");
			panel->SetAutoRun(false);
			panel->SetPosPixel({0, 320});
			panel->SetLocator(createLocatorY(32, 2, 64));
			g_ui->SetPanelParent(panel, panel_menu);

			std::array vec_control = {"+", "-"};

			for (auto &iter : vec_control)
			{
				UI::ButtonSprite *btn = g_ui->CreateButtonSpriteDefault(
					UI::Manager::ButtonStyle::NORMAL);
				btn->SetString(iter);
				panel->Add(btn);
			}
			_panelPerformance = panel;
		}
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
	UI::Panel *_panelMenu;

	UI::Panel *_panelBase;
	gcSprite _sprPanda;

	UI::Panel *_panelLink;

	UI::Panel *_panelPerformance;
	struct Ball
	{
		gcSprite _spr;
		Position _v;
	};
	std::vector<Ball> _vecBall;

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
			_sprPanda->SetColor(_sprPanda->GetColor() + Color{0, 0, 0, speed_alpha});
		else if (i == 9)
			_sprPanda->SetColor(_sprPanda->GetColor() + Color{0, 0, 0, -speed_alpha});
		_sprPanda->Render();
	}
	void _udpate_link()
	{
		// SetVisibleOnly(_panelLink);
	}
	void _update_performance()
	{
		_panelPerformance->Update();
		size_t i = _panelPerformance->GetClickIndex();
		if (i == 0)
			_add_test();
		else if (i == 1)
			_del_test();

		Position size_window = toPosition(g_system->GetWindowSize());
		for (auto &ball : _vecBall)
		{
			Position pos = ball._spr->GetCoor()->GetPosition();
			Position pos_next = pos + ball._v * g_time->GetDelta();

			if (pos_next[0] < 0)
			{
				ball._v[0] = -ball._v[0];
				pos_next[0] = 0;
			}
			else if (pos_next[0] > size_window[0])
			{
				ball._v[0] = -ball._v[0];
				pos_next[0] = size_window[0];
			}

			if (pos_next[1] < 0)
			{
				ball._v[1] = -ball._v[1];
				pos_next[1] = 0;
			}
			else if (pos_next[1] > size_window[1])
			{
				ball._v[1] = -ball._v[1];
				pos_next[1] = size_window[1];
			}

			ball._spr->GetCoor()->SetPosition(pos_next);
			ball._spr->Render();
		}
	}

	void _add_test()
	{
		for (size_t i = 0; i < 5000; ++i)
		{
			Ball ball;
			Float v = Random::Float(0_f, 100.0_f);
			Float direction = Random::Float(0_f, (Float)Math::PI(2));
			// 初速度
			ball._v[0] = v * cos(direction);
			ball._v[1] = v * sin(direction);

			ball._spr = g_factory->CreateSprite(fmt::format("cat_girl.{}", Random::Integer(0, 106)));

			ball._spr->SetOrder(0.5f);
			ball._spr->CreateCoor();
			ball._spr->GetCoor()->SetPosition(toPosition(g_system->GetWindowSize() / 2u));
			_vecBall.push_back(ball);
		}
	}
	void _del_test()
	{
		_vecBall.resize(std::min(_vecBall.size(), (size_t)1000));
	}
};