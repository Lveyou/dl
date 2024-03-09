#pragma once

#include <dl_ui.h>
#include <dl_type.h>
using namespace dl;

class UISprite : public Scene
{
public:
	UISprite()
	{
		UI::Panel* panel = CreatePanel("root");
		panel->SetPosScale({ 0.0f, 0.0f });
		panel->SetPosPixel(POS_CONTENT);
		panel->SetAutoRun(false);
		panel->SetLocator(createLocatorX(200, 3, 100));

		{
			gcSprite spr = g_factory->CreateSprite("panda");

			spr->SetQuad(Every::Mul(spr->GetQuad(), 0.25f));
			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
			panel->Add(ui_spr);
		}

		/*{
			gcSprite spr = g_factory->CreateSpriteDefault();
			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
			panel->Add(ui_spr);
		}*/

	}
};