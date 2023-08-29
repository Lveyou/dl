/**
* @file		ui_main.h
* @brief	主界面
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-13
*
* @note
*/
#pragma once

#include <dl_ui.h>
using namespace dl;

class UIMain
{
public:
	UIMain()
	{
		_panel = g_ui->CreatePanel();
		_panel->SetPosScale({ 0.5f, 0.1f });
		_panel->SetLocator("main");

		{
			UI::Text* txt = g_ui->CreateText("title");
			txt->SetString("dl库测试程序v0.1");
			_panel->Add(txt->GetCpt());
		}

		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault();
			_panel->Add(btn->GetCpt());
		}

		_btn = UI::ButtonTextColor::Create(g_factory->CreateText(0, 64), {}, {});
		_btn->GetCoor()->SetPosition({ 200,200 });
		_btn->SetString("button");
	}

	void Run()
	{
		_btn->Update();
		_btn->Render();
	}
	~UIMain()
	{
		delete _btn;
	}
private:
	UI::Panel* _panel;
	UI::ButtonTextColor *_btn;
};