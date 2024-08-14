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
		_act1 = g_factory->CreateActor("drone");
		_act2 = g_factory->CreateActor("ak47");
		_act3 = g_factory->CreateActor("man");

		_act->GetTrans()->SetTranslation({ 0, 0, 0 });
		_act1->GetTrans()->SetTranslation({ 50, 0, 0 });
		_act2->GetTrans()->SetTranslation({ 200, 0, 0 });
		_act3->GetTrans()->SetTranslation({ 300, 0, 0 });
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
		_act1->Update();
		_act1->Render();
		_act2->Render();
		_act3->Update();
		_act3->Render();
	}

private:
	gcActor _act;
	gcActor _act1;
	gcActor _act2;
	gcActor _act3;
	bool _bControl;
};