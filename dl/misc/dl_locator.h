/**
* @file		dl_locator.ixx
* @brief	定位器2d
*
*
* @version	1.1
* @author	lveyou
* @date		22-10-06
*
* @note		如果元素过大，可以占2行或更多
*/
#pragma once

#include "io/dl_log.h"
#include "math/dl_math.h"

namespace dl
{
//! 定位器
class Locator
{
public:
	//! 布局方式
	enum class Layout
	{
		ROW,	//!< 行
		COLUMN,	//!< 列
		DIAGONAL,//!< 斜着
	};

	static Layout String2Layout(std::string_view str)
	{
		if (String::EqualToLower(str, "row"))
			return Layout::ROW;
		if (String::EqualToLower(str, "col"))
			return Layout::COLUMN;
		if (String::EqualToLower(str, "diag"))
			return Layout::DIAGONAL;
		log_err("未知布局格式：{}", str);
		return Layout::ROW;
	}

	//! 创建参数
	struct SL
	{
		Position _start;//!< 初始位置
		Position _dt;//!< 每项偏移
		Layout _layout;//!< 布局方向
		size_t _num;//!<  换行，0为不换行
		SL() :
			_start{},
			_dt{ 32, 0 },
			_layout{ Layout::ROW },
			_num{ 0 }
		{}

		bool Check()
		{
			return (_layout == Layout::ROW && _dt[0])
				|| (_layout == Layout::COLUMN && _dt[1])
				|| (_layout == Layout::DIAGONAL && _dt[0] && _dt[1]);
		}
	};
	/**
	* @brief 初始化
	*/
	Locator(const SL& sl = SL()) :
		_sl{sl},
		_x{0},
		_y{0}
	{
		if (!_sl.Check())
		{
			log_err0("定位器无效！");
			_sl = SL();
		}
	}
	/**
	* @brief 添加一个元素，并返回位置
	* @param[in] size 元素大小
	* @param[in] offset 额外偏移
	*/
	Position Get(const Size& size, const Position& offset = {})
	{
		if (_sl._layout == Layout::ROW)
		{
			unsigned dx = (Float)size[0] / abs(_sl._dt[0]);
			++dx;
			if (_sl._num && dx + _x > _sl._num)
			{//需要换行
				++_y;
				_x = 0;
				if (dx > _sl._num)
				{
					log_warn0("元素过宽！");
				}
			}
			Position ret = _sl._start + (_sl._dt * toPosition(_x, _y)) + offset;
			_x += dx;
			return ret;
		}
		else if (_sl._layout == Layout::COLUMN)
		{
			unsigned dy = (Float)size[1] / abs(_sl._dt[1]);
			++dy;
			if (_sl._num && dy + _y > _sl._num)
			{//需要换行
				++_x;
				_y = 0;
				if (dy > _sl._num)
				{
					log_warn0("元素过高！");
				}
			}
			Position ret = _sl._start + (_sl._dt * toPosition(_x, _y)) + offset;
			_y += dy;
			return ret;
		}
		else if (_sl._layout == Layout::DIAGONAL)
		{
			unsigned dx = (Float)size[0] / abs(_sl._dt[0]);
			unsigned dy = (Float)size[1] / abs(_sl._dt[1]);
			Position ret = _sl._start + (_sl._dt * toPosition(_x, _y)) + offset;
			_x += dx;
			_y += dy;
			return ret;
		}
		else
			assert(0);
	}

	Size GetSize()
	{
		return Math::CastU(toPosition(_x, _y) * _sl._dt);
	}

private:
	SL _sl;
	size_t _x;//当前x
	size_t _y;//当前y
};

}
