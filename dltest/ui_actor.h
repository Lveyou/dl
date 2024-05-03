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
		_act = g_factory->CreateActor("room");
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

		_act->Render();
	}

private:
	gcActor _act;
	bool _bControl;
};