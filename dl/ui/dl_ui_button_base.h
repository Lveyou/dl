/**
* @file		dl_ui_button_base.h
* @brief	UI系统之按钮基类
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-08
*
* @note		按钮、开关、Radio的逻辑相似，都算Control
* @note		以主流的界面设计（渐变效果）
* @note		状态是瞬间切换，方便代码处理（界面是渐变处理）
* @note		tab等操作与控件无关，在Panel处理（添加一个合适大小的选中框）
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "math/dl_coor.h"
#include "dl_type.h"
#include "io/dl_input.h"
#include "math/dl_align.h"
#include "misc/dl_component_use.h"

namespace dl::UI
{

//! 按钮(Button、Switch、Radio）
class Button
{
public:
	enum class State
	{
		NORMAL, //!< 普通
		OVER,	//!< 经过（仅有光标时使用）
		DOWN,	//!< 按下
		DISABLE,//!< 禁用
		DOWN_OVER, //!< 按下经过（Switch使用）
		DOWN_DISABLE,//!< 按下禁用（Switch、Radio使用）
		MAX_NUM
	};

	enum class Mode
	{
		BUTTON, //!< 按钮
		SWITCH, //!< 开关，按下后不会自动弹起，再次点击后弹起
		RADIO,	//!< 收音机按钮，按下后就不能弹起，只能通过代码弹起
	};

	Button() :
		_state{ State::NORMAL },
		_statePre{ State::NORMAL },
		_mode{ Mode::BUTTON },
		_bOpen{ false },
		_isClick{ false },
		_bDisable{false},
		_cpt{ this }
	{
		_coor = Coor::Create();
		_init_cpt();
	}

	// 克隆使用，init_cpt不赋值值类的组件拷贝，需要手动处理
	Button(const Button& b) :
		_state{ b._state },
		_statePre{ b._statePre },
		_mode{ b._mode },
		_bOpen{ b._bOpen },
		_isClick{ b._isClick },
		_bDisable{ b._bDisable },
		_cptElemData{ b._cptElemData },
		_cpt{ this }
	{
		_coor = Coor::Create(const_cast<Button&>(b).GetCoor()->GetParent());
		_init_cpt();
	}


	void Update();
	void Render();

	/**
	* @brief 控件被点击
	* @note 对于 button来说，单击并释放才会触发
	* @note 对于 switch来说，单击并释放才会触发
	* @note 对于 radio来说，单击才会触发
	*/
	bool IsClick();
	/**
	* @brief 控件按下状态
	* @note 状态为DOWN
	*/
	bool IsDown()
	{
		return _state == State::DOWN;
	}

	//! 经过按钮，直到离开控件再次进入才会返回真
	bool IsThrough();

	bool IsRadio() { return _mode == Mode::RADIO; }
	/**
	* @brief 控件是选中状态
	* @note 仅 switch、radio有效
	*/
	bool IsSelect() { return _bOpen; }

	void SetSelect(bool open);

	void SetMode(Mode mode);

	void SetDisable(bool disable) { _bDisable = disable; }

	/**
	* @brief 设置按钮音效
	* @param[in] click 点击音效
	* @param[in] over 经过音效
	*
	* @note 默认为空字符串，为没有音效
	*/
	void SetSound(std::string_view click, std::string_view over)
	{
		_strSndClick = std::string{ click };
		_strSndOver = std::string{ over };
	}

	State GetState() { return _state; }

	Coor* GetCoor() { return _coor; }

	virtual Button* Clone() = 0;
	virtual bool IsPickup() = 0;
	virtual void SetOrder(float order) = 0;
	virtual Position GetSize() = 0;
	virtual Position GetAnchor() = 0;
	virtual void RenderDebug() = 0;

	void SetElementData(const Align::Direction2& hv, const Position& pos = {})
	{
		_cptElemData._hv = hv;
		_cptElemData._pos = pos;
		_refresh_element_data();
	}
	void SetElementDataRunAble(bool able)
	{
		_cptElemData._bRunAble = able;
	}
	void SetElementDataAutoSize(bool parent_w, bool parent_h)
	{
		_cptElemData._bParentW = parent_w;
		_cptElemData._bParentH = parent_h;
	}

	Components* GetCpt() { return &_cpt; }

	Mode GetMode() { return _mode; }

	// not use
	static Button* GetClickControl()
	{
		return _clickControl;
	}

	virtual ~Button()
	{
		if (_clickControl == this)
			_clickControl = nullptr;
		delete _coor;
	}
private:
	State _state;
	State _statePre;
	bool _bDisable;

	Mode _mode;
	bool _bOpen;//! 普通按钮不使用
	bool _isClick;//! 点击

	//! 经过与点击音效
	std::string _strSndClick;
	std::string _strSndOver;
protected:
	Coor* _coor;

	//! 返回索引
	std::size_t GetIndex(State state)
	{
		if (_bDisable)
		{
			if (state == State::NORMAL || state == State::OVER)
				return 3;
			else
				return 4;
		}
		else
		{
			return (std::size_t)state;
		}
	}

	//
	void _refresh_element_data()
	{
		_cptElemData._size = GetSize();
		_cptElemData._anchor = GetAnchor();
	}

	constexpr bool _use_over()
	{
#if DL_PLATFORM == DL_PLATFORM_ANDROID
		return false;
#else
		return true;
#endif
	}
private:
	//--------------------------组件------------------------
	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::Update _cptUpdate;
	Cpt::Render _cptRender;
	Cpt::IsPickup _cptIsPickup;
	Cpt::SetOrder _cptSetOrder;
	Cpt::GetCoor _cptGetCoor;
	Cpt::IsClick _cptIsClick;
	Cpt::IsDown _cptIsDown;
	Cpt::IsSelect _cptIsOpen;
	Cpt::SetSelect _cptSetOpen;
	Cpt::RenderDebug _cptRenderDebug;
	Cpt::ElementData _cptElemData;
	Cpt::Clone _cptClone;
	Cpt::GetSize _cptGetSize;

	void _delete_this() { delete this; }

	Components* _clone()
	{
		return Clone()->GetCpt();
	}

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&Button::_delete_this, this);
		_cptUpdate = std::bind(&Button::Update, this);
		_cptRender = std::bind(&Button::Render, this);
		_cptIsPickup = std::bind(&Button::IsPickup, this);
		_cptSetOrder = std::bind(&Button::SetOrder, this, std::placeholders::_1);
		_cptGetCoor = std::bind(&Button::GetCoor, this);
		_cptIsClick = std::bind(&Button::IsClick, this);
		_cptIsDown = std::bind(&Button::IsDown, this);
		_cptIsOpen = std::bind(&Button::IsSelect, this);
		_cptSetOpen = std::bind(&Button::SetSelect, this, std::placeholders::_1);
		_cptRenderDebug = std::bind(&Button::RenderDebug, this);
		_cptClone = std::bind(&Button::_clone, this);
		_cptGetSize = std::bind(&Button::GetSize, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptIsPickup);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptGetCoor);
		_cpt.PushBack(&_cptIsClick);
		_cpt.PushBack(&_cptIsDown);
		_cpt.PushBack(&_cptIsOpen);
		_cpt.PushBack(&_cptSetOpen);
		_cpt.PushBack(&_cptRenderDebug);
		_cpt.PushBack(&_cptClone);
		_cpt.PushBack(&_cptGetSize);

		_cpt.PushBack(&_cptElemData);
	}


	static Button* _clickControl;//防止在按钮外面按下左键移动到按钮内也能触发Click

	/**
	* @brief 重载此函数，制定控件行为
	*/
	virtual void UpdateChild(State state_pre, State state) = 0;
	virtual void RenderChild(State state_pre, State state) = 0;

	void _update_button();
	void _update_switch();
	void _update_radio();
};

using ButtonMode = Button::Mode;
using ButtonState = Button::State;

}

#endif