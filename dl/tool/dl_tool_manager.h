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
		_ruler->Update();
	}
	void Render()
	{
		_debugInfo->Render();
		_ruler->Render();
	}
	~Manager()
	{
		delete _debugInfo;
		delete _ruler;
	}
private:
	UI::Panel* _panel;
	UI::Panel* _panelSwt;
	Tool::DebugInfo* _debugInfo;
	Tool::Ruler* _ruler;

	void _init()
	{
		_debugInfo = Tool::DebugInfo::Create();
		_ruler = Tool::Ruler::Create();

		_panel = g_ui->CreatePanel();
		{
			UI::Background* bg = g_ui->CreateBackgroundDefault();
			bg->SetSize({ 400, 300 });
			_panel->Add(bg);
		}
		{
			_panelSwt = g_ui->CreatePanel(_panel);
			_panelSwt->SetLocator(createLocatorY(20));

			auto arr = { "总开关", "显示帧率", "使用尺子" };
			for(auto& str : arr)
			{
				auto btn = g_ui->CreateButtonSpriteDefault(UI::Manager::ButtonStyle::SWITCH);
				btn->SetString(str);
				_panelSwt->Add(btn);
			}
		}
	}
};

}
#endif