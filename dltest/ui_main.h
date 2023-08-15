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

#include "ui/dl_ui.h"
using namespace dl;

class UIMain
{
public:
	UIMain()
	{
		_panel = g_ui->CreatePanel();
		_panel->Add("ui/main.json");
	}
private:
	UI::Panel* _panel;
};