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
#include "misc/dl_layout.h"

namespace dl
{
//! 定位器
class Locator
{
public:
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
			_layout{ Layout::X },
			_num{ 0 }
		{}

		bool Check()
		{
			// 由于需要计算大小，必须dt合法
			return (_layout == Layout::X && _dt[0])
				|| (_layout == Layout::Y && _dt[1])
				|| (_layout == Layout::XY && _dt[0] && _dt[1])
				|| (_layout == Layout::ORIGIN && _dt[0] == 0 && _dt[1] == 0);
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
		if (_sl._layout == Layout::X)
		{
			unsigned dx = (Float)size[0] / std::abs(_sl._dt[0]);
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
		else if (_sl._layout == Layout::Y)
		{
			unsigned dy = (Float)size[1] / std::abs(_sl._dt[1]);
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
		else if (_sl._layout == Layout::XY)
		{
			unsigned dx = (Float)size[0] / std::abs(_sl._dt[0]);
			unsigned dy = (Float)size[1] / std::abs(_sl._dt[1]);
			Position ret = _sl._start + (_sl._dt * toPosition(_x, _y)) + offset;
			_x += dx;
			_y += dy;
			return ret;
		}
		else if (_sl._layout == Layout::ORIGIN)
		{
			return _sl._start;
		}
		else
			assert(0);
	}

	Size GetSize()
	{
		return toSizeNeg2Zero(toPosition(_x, _y) * _sl._dt);
	}

private:
	SL _sl;
	size_t _x;//当前x
	size_t _y;//当前y
};
/**
* @brief 创建定位器，横向布局
* @param[in] dx x轴偏移
* @param[in] num 每行多少个
* @param[in] dy y轴偏移
*/
inline Locator createLocatorX(float dx, std::size_t num = 0, float dy = 32.0f)
{
	Locator::SL sl;
	sl._dt = { dx, dy };
	sl._layout = Layout::X;
	sl._num = num;
	return sl;
}

inline Locator createLocatorY(float dy, std::size_t num = 0, float dx = 32.0f)
{
	Locator::SL sl;
	sl._dt = { dx, dy };
	sl._layout = Layout::Y;
	sl._num = num;
	return sl;
}
inline Locator createLocatorZero()
{
	Locator::SL sl;
	sl._dt = {};
	sl._layout = Layout::ORIGIN;
	sl._num = 0;
	return sl;
}


}
