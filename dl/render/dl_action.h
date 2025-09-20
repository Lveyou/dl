/**
* @file		dl_action.h
* @brief	动作系统
*
*
* @version	1.0
* @author	lveyou
* @date		24-01-25
*
*/
#pragma once

#include <list>

#include "render/dl_action_def.h"

namespace dl
{
//! 动作系统管理器
class ActionManager
{
public:
	void Add(Action* act)
	{
		_allAction.push_back(act);
	}

	void Render()
	{

	}

#ifndef DL_DISABLE_RENDER
	void ExCreateCurtain(FloatTime t);
#endif

	//! 由system调用
	void _update();

	~ActionManager();
private:
	std::list<Action*> _allAction;
};

extern ActionManager* g_action;
}
