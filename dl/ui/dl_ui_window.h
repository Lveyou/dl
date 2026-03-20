/**
* @file		dl_ui_window.h
* @brief	UI之窗口
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-20
*
* @note		具有背景、可拖拽、关闭按钮的Panel
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component_use.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"

namespace dl::UI
{
//! ui窗口
class Window
{
public:
	void Update()
	{
		_panel->Update();
	}

	void Render()
	{ }

	bool IsPickup()
	{
		return _panel->IsPickup();
	}
	
	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_panel->SetOrder(order);
	}


	//! 设置大小
	void SetSize(const Position& size)
	{
		_panel->SetSize(size);
		_cptElemData._size = size;
	}

	void Center()
	{
		_panel->SetPosScale({ 0.5f, 0.5f });
		_panel->SetAlign(Align::CC);
	}

	void SetBackground(UI::Background* bg)
	{
		if (_bg)
			GetPanel()->Del(_bg);

		GetPanel()->Add(bg);
		_bg = bg;
	}


	Coor* GetCoor() { return _panel->GetCoor(); }

	void RenderDebug()
	{ }

	UI::Panel* GetPanel() { return _panel; }

	Components* GetCpt() { return &_cpt; }


	~Window() {}
protected:
	Window() :
		_cpt{ this },
		_bg{ nullptr }
	{
		_init_cpt();
		_init();
	}
private:

	Panel* _panel;
	Background* _bg;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Update _cptUpdate;
	Cpt::Render _cptRender;
	Cpt::GetCoor _cptGetCoor;
	Cpt::RenderDebug _cptRenderDebug;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; } 

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&Window::_delete_this, this);
		_cptSetOrder = std::bind(&Window::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&Window::Update, this);
		_cptRender = std::bind(&Window::Render, this);
		_cptGetCoor = std::bind(&Window::GetCoor, this);
		_cptRenderDebug = std::bind(&Window::RenderDebug, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor);
		_cpt.PushBack(&_cptRenderDebug);
		
		_cpt.PushBack(&_cptElemData);
	}
	
	void _init();
};
}

#endif