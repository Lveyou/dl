#include "ui_crypto.h"

UICrypto::UICrypto()
{
	_panel = g_ui->CreatePanel();
	_panel->SetPosScale({ 0.0f, 0.0f });
	_panel->SetPosPixel(POS_CONTENT);
	_panel->SetAutoRun(false);

	UI::Panel* panel_menu = g_ui->CreatePanel();
	panel_menu->SetLocator(createLocatorX(128, 4));
	g_ui->SetPanelParent(panel_menu, _panel);
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("快速异或（XOR）");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("中文编码（Han256）");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("Base64");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("Md5（不安全）");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("Crc32");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("Blake2b（替代Md5）");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("AES");
		panel_menu->Add(btn);
	}
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("RSA");
		panel_menu->Add(btn);
	}
	_panelMenu = panel_menu;


	_init_xor();
}

void UICrypto::Update()
{
	_panel->Update(); 
	std::size_t i = _panelMenu->GetSelectIndex();
	if (i == 0)
	{
		_run_xor();
	}
	else if (i == 1)
	{

	}
	else if (i == 2)
	{

	}
	else if (i == 3)
	{

	}
	else if (i == 4)
	{

	}
	else if (i == 5)
	{

	}
}

void UICrypto::Render()
{
	_panel->Render();
	
}

void UICrypto::_init_xor()
{
	{
		_panelXorA = g_ui->CreatePanel();
		_panelXorA->SetPosScale({ 0.0f, 0.0f });
		_panelXorA->SetPosPixel(POS_CONTENT_A);
		_panelXorA->SetAutoRun(false);
		_panelXorA->SetLocator(createLocatorY(160));

		{
			UI::EditBox* edt = g_ui->CreateEditBoxDefault(false);
			edt->SetStringTip("utf8格式");
			_panelXorA->Add(edt);
		}
		{
			UI::EditBox* edt = g_ui->CreateEditBoxDefault(false);
			edt->SetStringTip("16进制");
			_panelXorA->Add(edt);
		}
	}
	
	{
		_panelXorB = g_ui->CreatePanel();
		_panelXorB->SetPosScale({ 0.0f, 0.0f });
		_panelXorB->SetPosPixel(POS_CONTENT_B);
		_panelXorB->SetAutoRun(false);
		_panelXorB->SetLocator(createLocatorY(160));

		{
			UI::EditBox* edt = g_ui->CreateEditBoxDefault(false);
			edt->SetStringTip("utf8格式");
			_panelXorB->Add(edt);
		}
		{
			UI::EditBox* edt = g_ui->CreateEditBoxDefault(false);
			edt->SetStringTip("16进制");
			_panelXorB->Add(edt);
		}
	}
	
}

void UICrypto::_run_xor()
{
	_panelXorA->Update();
	_panelXorB->Update();

	auto fn_run = [&]()
		{
			UI::EditBox* edt_a = _panelXorA->ExGetEditBox(0);
			UI::EditBox* edt_a_16 = _panelXorA->ExGetEditBox(1);
			UI::EditBox* edt_b = _panelXorB->ExGetEditBox(0);
			UI::EditBox* edt_b_16 = _panelXorB->ExGetEditBox(1);
			assert(edt_a && edt_b && edt_a_16 && edt_b_16);
			if (!(edt_a && edt_b && edt_a_16 && edt_b_16))
				return;

			if (edt_a->IsChange())
			{
				std::string str = edt_a->GetString();
				BufferView buf = CreateBufferView(str);

				edt_a_16->SetString(to_string_hex(buf));

				Crypto::EncryptFast(buf);
				edt_b->SetString(str);
				/*if (CodeCvt::Utf8::Check(str))
					
				else
					edt_b->SetString("异或后非字符串");*/
				edt_b_16->SetString(to_string_hex(buf));
			}
		};
	fn_run();

	_panelXorA->Render();
	_panelXorB->Render();
}
