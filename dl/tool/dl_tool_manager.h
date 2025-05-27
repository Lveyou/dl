/**
* @file		dl_tool_manager.h
* @brief	集合多个工具的界面
*
*
* @version	1.0
* @author	lveyou
* @date		25-05-28
*
*/
#pragma once

#ifndef DL_DISABLE_RENDER

namespace dl::Tool
{
class Manager
{
public:
	static Manager* Create()
	{
		Manager* ret = new Manager;
		ret->_init();
		return ret;
	}

	void Update()
	{
		if (g_input->KeyDown(KeyCode::F11))
			_bVisible = !_bVisible;
		else if (_btnClose->IsClick())
			_bVisible = false;

		if (_bVisible)
			_panel->Update();
		//
		if (_panelSwt->IsSelectIndex(0))
		{
			if (_panelSwt->IsSelectIndex(2))
				_ruler->Update();
			if (_panelSwt->IsSelectIndex(4))
				g_ui->SetHide(g_input->KeyState(KeyCode::F2));
		}
		// 删除缓存
		if (_panelBtn->GetClickIndex() == 0)
		{
			g_factory->DeleteBinary(false, true, false);
		}

		// 分辨率控制
		/*if (g_input->KeyUp(KeyCode::KEY1))
			g_system->SetFullScreen(FullScreenMode::WINDOW, { 800, 600 });
		else if (g_input->KeyUp(KeyCode::KEY2))
			g_system->SetFullScreen(FullScreenMode::FULL, { 800, 600 });
		else if (g_input->KeyUp(KeyCode::KEY3))
			g_system->SetFullScreen(FullScreenMode::FULL_WINDOW);*/
	}
	void Render()
	{
		if (_panelSwt->IsSelectIndex(0))
		{
			if (_panelSwt->IsSelectIndex(1))
				_debugInfo->Render("按F11打开调试工具");
			if (_panelSwt->IsSelectIndex(2))
				_ruler->Render();
			if (_panelSwt->IsSelectIndex(3))
			{
				if (g_input->KeyState(KeyCode::F1))
				{
					g_ui->RenderDebug();
				}
			}
		}
	}
	void SetVisible(bool visible) { _bVisible = visible; }
	void SetSwitchAll(bool open)
	{
		_panelSwt->ElementSetSelect(0, open);
	}

	Manager() :
		_bVisible{ true }
	{
	}
	~Manager()
	{
		delete _debugInfo;
		delete _ruler;
	}
private:
	UI::Panel* _panel;
	UI::Panel* _panelSwt;
	UI::Panel* _panelBtn;
	Tool::DebugInfo* _debugInfo;
	Tool::Ruler* _ruler;

	Cpt::Drag _drag;
	UI::Button* _btnClose;

	bool _bVisible;
	
	void _init()
	{
		_debugInfo = Tool::DebugInfo::Create();
		_ruler = Tool::Ruler::Create();

		_panel = g_ui->CreatePanel();
		_panel->SetAutoRun(false);
		_panel->SetSize({ 800, 600 });
		_panel->SetPosScale({ 0.5f, 0.5f });
		_panel->SetAlign(Align::CC);
		{
			UI::Background* bg = g_ui->CreateBackgroundDefault();
			bg->SetSize({ 800, 600 });
			_drag._bControlPanel = true;
			bg->GetCpt()->PushBack(&_drag);
			_panel->Add(bg);

			auto btn = g_ui->CreateButtonSpriteDefault(UI::Manager::ButtonStyle::CLOSE);
			btn->SetElementData(Align::RT, { 800, 0 });
			_panel->Add(btn);
			_btnClose = btn;
		}
		{
			_panelSwt = g_ui->CreatePanel(_panel);
			_panelSwt->SetLocator(createLocatorY(20));
			_panelSwt->SetPosPixel({ 60, 54 });

			auto arr = { "总开关", "显示帧率", "使用尺子", "F1显示ui框架", "F2隐藏UI"};
			for(auto& str : arr)
			{
				auto btn = g_ui->CreateButtonSpriteDefault(UI::Manager::ButtonStyle::SWITCH);
				btn->SetString(str);
				btn->SetSelect(true);
				_panelSwt->Add(btn);
			}
		}
		{
			_panelBtn = g_ui->CreatePanel(_panel);
			_panelBtn->SetLocator(createLocatorY(20));
			_panelBtn->SetPosPixel({ 60 + 400, 54 });

			auto arr = { "清除缓存" };
			for (auto& str : arr)
			{
				auto btn = g_ui->CreateButtonSpriteDefault(UI::Manager::ButtonStyle::NORMAL);
				btn->SetString(str);
				_panelBtn->Add(btn);
			}
		}
	}
};

}
#endif