#pragma once

#include <dl_ui.h>
using namespace dl;

class UIGfx
{
public:
	UIGfx()
	{
		_panel = g_ui->CreatePanel();

		{
			UI::Panel* panel = g_ui->CreatePanel();
		}
	}
private:
	UI::Panel* _panel;
};