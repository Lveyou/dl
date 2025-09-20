/**
* @file		dl_action_def.h
* @brief	动作定义
*
*
* @version	1.0
* @author	lveyou
* @date		24-01-25
*
*/
#pragma once

#include <functional>

#include "dl_type.h"
#include "dl_range.h"
#include "misc/dl_timer.h"
#include "io/dl_log.h"
#include "math/dl_algorithm.h"
#include "base/dl_color.h"

namespace dl
{
//! 动作系统对象
class Action
{
	friend class ActionManager;
public:
	bool IsFinish()
	{
		return _count == 0;
	}
	//! 返回进度0-1
	FloatTime GetK();
protected:
	virtual void Update() = 0;

	Action(FloatTime t) :
		_cur{ 0 },
		_max{ t },
		_count{ 1 }
	{}
	virtual ~Action() {}
private:
	FloatTime _cur;
	FloatTime _max;
	size_t _count; // 剩余次数
	// 完成状态
	// _cur ~= 0 && _cur < _max
	// _count = 0

	// 返回真表示完成
	bool _update(FloatTime dt)
	{
		if (_count == 0)
			return true;
		_cur += dt;
		while (_cur >= _max)
		{
			_cur -= _max;
			--_count;
		}
		return false;
	}
};
//! 变色
class ActionColor : public Action
{
public:
	using Func = std::function<void(ActionColor*)>;
	ActionColor(FloatTime t, Func func) :
		Action{ t },
		_func{ func },
		_col{ ColorDef::RED, ColorDef::GREEN }
	{}
	virtual void Update() override
	{
		_func(this);
	}
	//! 设置颜色插值
	void SetColor(const std::array<Color, 2>& col)
	{
		_col = col;
	}
	//! 返回当前插值颜色
	Color GetColor()
	{
		return Each::Lerp(_col[0], _col[1], GetK());
	}
private:
	std::array<Color, 2> _col;
	Func _func;
};

}
