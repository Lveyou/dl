#pragma once

#include <dl.h>
using namespace dl;

class UIAudio
{
public:
	UIAudio()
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
			btn->SetString("wanwu");
			panel_menu->Add(btn);
		}
		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
				UI::Manager::ButtonStyle::LONG);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString("qimeidi");
			panel_menu->Add(btn);
		}

		_panelMenu = panel_menu;

		_coorRender = Coor::Create(_panelMenu->GetCoorRef());
		_coorRender->SetPosition({ 200, 150 });

		_snd = g_audio->Create("wanwu");
		if (!_snd)
		{
			log_err("音效创建失败：{}", "wanwu");
			_snd = g_audio->CreateDefault();
		}
	}

	void Update()
	{
		_panel->Update();
	}
	void _play_by_name(const char* ctr)
	{
		if (ctr == "")
			return;
		_snd = g_audio->Create(ctr);
		if (!_snd)
		{
			log_err("音效创建失败：{}", ctr);
			_snd = g_audio->CreateDefault();
		}
		if (_snd && !_snd->IsPlaying())
			_snd->Play();
	}
	void Render()
	{
		_panel->Render();
		g_gfx->RenderCoor(_coorRender, false);
		g_gfx->SetCoor(_coorRender);
		std::size_t i = _panelMenu->GetSelectIndex();
		if (_selectidx != i)
		{
			_snd->Stop();
			if (i == 0)
			{
				_play_by_name("wanwu");
			}
			else if (i == 1)
			{
				_play_by_name("qimeidi");
			}
		}
		_selectidx = i;
	}
	~UIAudio()
	{
		delete _coorRender;
	}
private:
	UI::Panel* _panel;
	UI::Panel* _panelMenu;
	Coor* _coorRender;
	gcSound _snd;
	size_t _selectidx = -1;
};