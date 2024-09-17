#pragma once

#include <dl_ui.h>
#include <dl_type.h>
using namespace dl;

class UIActor : public UI::Scene
{
public:
	UIActor() :
		_bControl{ false }
	{
		//_vecAct.push_back(g_factory->CreateActor("room"));
		//_vecAct.push_back(g_factory->CreateActor("drone"));

		/*_vecAct.push_back(g_factory->CreateActor("ak47"));
		_vecAct.push_back(g_factory->CreateActor("man"));
		_vecAct.push_back(g_factory->CreateActor("dog"));
		_vecAct.push_back(g_factory->CreateActor("helmet"));*/
		//_vecAct.push_back(g_factory->CreateActor("soldier"));
		//_vecAct.push_back(g_factory->CreateActor("axis"));

		_cur = 0;
	}
	~UIActor()
	{}

	virtual void Update() override
	{
		if (g_input->KeyUp(KeyCode::TAB))
			_bControl = !_bControl;

		if(_bControl)
			g_factory->GetCamera()->RunControllerFPS();
		else
			g_system->SetCursorMode(System::CursorMode::NORMAL);

		if (g_input->KeyDown(KeyCode::KEY1))
			_cur = 0;
		else if (g_input->KeyDown(KeyCode::KEY2))
			_cur = 1;
		else if (g_input->KeyDown(KeyCode::KEY3))
			_cur = 2;
		else if (g_input->KeyDown(KeyCode::KEY4))
			_cur = 3;
		else if (g_input->KeyDown(KeyCode::KEY5))
			_cur = 4;
		else if (g_input->KeyDown(KeyCode::KEY6))
			_cur = 5;
		else if (g_input->KeyDown(KeyCode::KEY7))
			_cur = 6;
		else if (g_input->KeyDown(KeyCode::KEY8))
			_cur = 7;
		else if (g_input->KeyDown(KeyCode::KEY9))
			_cur = 8;

		if (_cur < _vecAct.size())
		{
			if (_vecAct[_cur]->HasAni() && g_input->KeyState(KeyCode::SPACE))
				_vecAct[_cur]->Update();
			_vecAct[_cur]->Render();
		}
		g_gfx->SetColor(ColorDef::AXIS_X);
		g_gfx->Line({}, { 100, 0, 0 });
		g_gfx->SetColor(ColorDef::AXIS_Y);
		g_gfx->Line({}, { 0, 100, 0 });
		g_gfx->SetColor(ColorDef::AXIS_Z);
		g_gfx->Line({}, { 0, 0, 100 });
	}

private:
	std::vector<gcActor> _vecAct;
	bool _bControl;
	size_t _cur;
};