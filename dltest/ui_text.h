#pragma once

#include <dl_ui.h>
using namespace dl;

class UIText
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
			txt->SetString("单行固定大小文本");
			_panel->Add(txt->GetCpt());
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("多行固定大小文本\n新的一行");
			_panel->Add(txt->GetCpt());
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("标签文本（字体）\n[f_0]小字体");
			_panel->Add(txt->GetCpt());
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->GetText()->SetColor(ColorDef::GREEN, TextParam::OUTLINE);
			txt->GetText()->SetColor(ColorDef::GREEN, TextParam::SHADOW);
			txt->SetString("标签文本（大小）\n[s_8]小字体\n[s_12_1_0]中字体\n[s_16_0_1]大字体");
			_panel->Add(txt->GetCpt());
		}
		{
			UI::Text* txt = g_ui->CreateTextDefault();
			txt->GetText()->SetFormat(true);
			txt->SetString("标签文本（颜色\n[c_red]红色\n[c_green]绿色\n[c_blue]蓝色");
			_panel->Add(txt->GetCpt());
		}
	}

	void Update()
	{
		_panel->Update();
	}
	void Render()
	{
		_panel->Render();
	}
private:
	UI::Panel* _panel;
};