#pragma once

#include <dl.h>
using namespace dl;

#include "ui_def.h"

constexpr Position POS_CONTENT_A = POS_CONTENT + Position{ 0, 100 };
constexpr Position POS_CONTENT_B = POS_CONTENT + Position{ 300, 100 };

class UICrypto
{
public:
	UICrypto();

	void Update();
	void Render();
	~UICrypto()
	{
	}
private:
	UI::Panel* _panel;
	UI::Panel* _panelMenu;

	UI::Panel* _panelXorA;
	UI::Panel* _panelXorB;

	UI::Panel* _panelHanA;
	UI::Panel* _panelHanB;

	UI::Panel* _panelBase64A;
	UI::Panel* _panelBase64B;

	void _init_xor();
	void _run_xor();

	void _init_han();
	void _run_han();

	void _init_base64();
	void _run_base64();
};