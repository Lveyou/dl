#pragma once

#include <dl_ui.h>
#include <dl_type.h>
using namespace dl;

class UISprite : public Scene
{
public:
	UISprite()
	{
		_panel = g_ui->CreatePanel();
		_panel->SetPosScale({ 0.0f, 0.0f });
		_panel->SetPosPixel(POS_CONTENT);
		_panel->SetAutoRun(false);
		_panel->SetLocator(createLocatorX(200, 3, 100));

		{
			gcSprite spr = g_factory->CreateSprite("panda");

			spr->SetQuad(Every::Mul(spr->GetQuad(), 0.25f));
			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
			_panel->Add(ui_spr);
		}

		/*{
			gcSprite spr = g_factory->CreateSpriteDefault();
			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
			_panel->Add(ui_spr);
		}*/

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