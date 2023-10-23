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

#include "ui_gfx.h"
using namespace dl;

class UIMain
{
public:
	UIMain()
	{
		_panel = g_ui->CreatePanel();
		_panel->SetAutoRun(false);
		_panel->SetPosScale({ 0.5f, 0.1f });
		_panel->SetLocator("main");

		{
			UI::Text* txt = g_ui->CreateText("title");
			txt->SetString("dl库测试程序v0.1");
			_panel->Add(txt->GetCpt());
		}

		std::array menu = {
			"gfx", "sprite", "text"
		};
		for(auto& iter : menu)
		{
			UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault();
			btn->GetCpt()->SetName(iter);
			btn->SetMode(UI::ButtonMode::RADIO);
			btn->SetString(iter);
			_panel->Add(btn->GetCpt());
		}

		// 单独使用
		{
			_btn = UI::ButtonTextColor::Create(g_factory->CreateText(0, 64), {}, {});
			_btn->GetCoor()->SetPosition({ 200,200 });
			_btn->SetString("button");
		}
		
		{
			_lbx = g_ui->CreateListBoxDefault();
			for (std::size_t i = 0; i < 10; ++i)
			{
				UI::Panel* item = _lbx->PushBackItem();
				UI::Text* txt = item->GetText();
				if (txt)
					txt->SetString(fmt::format("lbx________________{}", i));
			}
			
		}
		
	}

	void Run()
	{
		std::string name = _panel->GetSelectName();
		if (name.empty())
		{
			_btn->Update();
			_lbx->Update();

			_btn->Render();
			_lbx->Render();

			_panel->Update();
			_panel->Render();

		}
		else if (name == "gfx")
		{
			_uiInfo._txtTitle->SetString("Graphics 基础绘图");
			_uiInfo._txtInfo->SetString("基本几何图形绘制");
			_uiInfo._panelInfo->Update();
			
			_uiInfo._panelInfo->Render();
		}

		if (!name.empty())
		{
			if (_uiInfo._btnBack->IsClick())
			{
				_panel->SetSelect(-1);
			}
		}
		
	}
	~UIMain()
	{
		delete _btn;
		delete _lbx;
	}
private:
	UI::Panel* _panel;// 主菜单

	struct UIInfo
	{
		UI::Panel* _panelInfo;// 界面介绍
		UI::Text* _txtTitle;
		UI::Text* _txtInfo;
		UI::ButtonSprite* _btnBack;

		UIInfo()
		{
			_panelInfo = g_ui->CreatePanel();
			_panelInfo->SetAutoRun(false);
			_panelInfo->SetPosScale({ 0.0f, 0.0f });
			_panelInfo->SetPosPixel({ 100, 0 });
			_panelInfo->SetLocator("main_info");

			_panelInfo->Add(createComponents());

			_txtTitle = g_ui->CreateText("t_normal");
			_panelInfo->Add(_txtTitle->GetCpt());

			_txtInfo = g_ui->CreateText("c_normal");
			_panelInfo->Add(_txtInfo->GetCpt());

			_panelInfo->Add(createComponents());

			_btnBack = g_ui->CreateButtonSpriteDefault();
			_btnBack->SetString("返回");
			_panelInfo->Add(_btnBack->GetCpt());
		}
	}_uiInfo;
	
	UIGfx _uiGfx;

	UI::ButtonTextColor *_btn;

	UI::ListBox* _lbx;
};