#pragma once

#include <dl_ui.h>
using namespace dl;

class UIText : public Scene
{
public:
	UIText()
	{
		_panel = g_ui->CreatePanel();
		_panel->SetPosScale({ 0.0f, 0.0f });
		_panel->SetPosPixel(POS_CONTENT);
		_panel->SetAutoRun(false);
		_panel->SetLocator(createLocatorX(200, 3, 100));

		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetBackground(true, ColorDef::RED);
			txt->SetString("abcdefghijklmnopqrst\n123456789!@#$%^&*()_+\nqb...||");
			_panel->Add(txt);
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("第一行\n第二行\n第三行");
			_panel->Add(txt);
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("标签文本（字体）\n[f_0]字体1");
			_panel->Add(txt);
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->GetText()->SetColor(ColorDef::RED, TextParam::OUTLINE);
			txt->GetText()->SetColor(ColorDef::RED, TextParam::SHADOW);
			txt->SetString("标签文本（大小）\n[s_8]小字体\n[s_12_1_0]中字体\n[s_16_0_1]大字体");
			_panel->Add(txt);
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("标签文本（颜色）\n[c_red]红色\n[c_green]绿色\n[c_blue]蓝色");
			_panel->Add(txt);
		}
	}

	virtual void Update() override
	{
		_panel->Update();
	}
	virtual void Render() override
	{
		_panel->Render();
	}
private:
	UI::Panel* _panel;
};