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
#include "dl_ui.h"
#include "tool/dl_tool_archiver.h"
#include "tool/dl_tool_debug_info.h"
#include "tool/dl_tool_ruler.h"

//! 常用工具
namespace dl::Tool
{

//! 工具集合
class Manager
{
public:
	static Manager* Create()
	{
		Manager* ret = new Manager;
		ret->_init();
		return ret;
	}

	void Update();
	void Render()
	{
		if (_panelSwt->IsSelectIndex(0))
		{
			if (_panelSwt->IsSelectIndex(1))
				_debugInfo->Render("按F11打开调试工具q");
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
	
	void _init();
};

}
#endif