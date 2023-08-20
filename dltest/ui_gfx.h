#pragma once

#include <dl_ui.h>

class PanelGfx
{
public:
	PanelGfx()
	{
		_panel = g_ui->CreatePanel();

		{
			UI::Text* txt = g_ui->CreateText("title");
			txt->SetString("图元绘图测试：\n你应该看");
			_panel->Add(txt->GetCpts());
		}
	}
private:
	UI::Panel* _panel;
};