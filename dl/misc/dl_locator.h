/**
* @file		dl_locator.h
* @brief	2d定位器
*
*
* @version	1.1
* @author	lveyou
* @date		22-10-06
*
* @note		默认值为不定位
*/
#pragma once

#include "io/dl_log.h"
#include "math/dl_math.h"
#include "misc/dl_layout.h"

namespace dl
{
//! 2d定位器
class Locator
{
public:
	//! 模式
	enum class Mode
	{
		DIRECT, // 直接定位，按i计算偏移
		ADAPT,	// 自适应，一个元素可能占多个位置
	};
	//! 创建参数
	struct SL
	{
		Position _start;//!< 初始位置
		Position _dt;//!< 每项偏移
		Layout _layout;//!< 布局方向
		size_t _num;//!<  换行，0为不换行
		Mode _mode;
		SL() :
			_start{},
			_dt{ 0, 0 },
			_layout{ Layout::ORIGIN },
			_num{ 0 },
			_mode{ Mode::DIRECT }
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
	*/
	Position Get(const Size& size);
	/**
	* @brief 添加一个元素，并返回位置
	* @param[in] i 元素索引
	*/
	Position Get(std::size_t i);

	bool ExGet(size_t i, const Size& size, Position& pos);

	Position GetSize()
	{
		size_t x = _x;
		size_t y = _y;
		switch (_sl._layout)
		{
		case Layout::X:
			++y;
			break;
		case Layout::Y:
			++x;
			break;
		case Layout::XY:
			break;
		case Layout::ORIGIN:
			++x;
			++y;
			break;
		default:
			assert(0);
		}
		return toPosition(x, y) * _sl._dt;
	}

	Mode GetMode() { return _sl._mode; }
	Layout GetLayout() { return _sl._layout; }

	Float GetDx() const
	{
		return _sl._dt[0];
	}
	Float GetDy() const
	{
		return _sl._dt[1];
	}
	void SetX(size_t x)
	{
		_x = x;
	}
	void SetY(size_t y)
	{
		_y = y;
	}
	void Reset()
	{
		_x = 0;
		_y = 0;
	}
private:
	SL _sl;
	size_t _x;	// 最后Get后，下一个的x
	size_t _y;	// 最最后Get后，下一个的y

	Position _get_direct(std::size_t i);
	Position _get_adapt(const Size& size);
};
/**
* @brief 创建定位器，横向布局
* @param[in] dx x轴偏移
* @param[in] num 每行多少个
* @param[in] dy y轴偏移
*/
inline Locator createLocatorX(float dx, std::size_t num = 0, float dy = 32.0f,
	Locator::Mode mode = Locator::Mode::DIRECT)
{
	Locator::SL sl;
	sl._dt = { dx, dy };
	sl._layout = Layout::X;
	sl._num = num;
	sl._mode = mode;
	return sl;
}

inline Locator createLocatorY(float dy, std::size_t num = 0, float dx = 32.0f,
	Locator::Mode mode = Locator::Mode::DIRECT)
{
	Locator::SL sl;
	sl._dt = { dx, dy };
	sl._layout = Layout::Y;
	sl._num = num;
	sl._mode = mode;
	return sl;
}
//! 返回start位置
inline Locator createLocatorZero()
{
	Locator::SL sl;
	sl._dt = {};
	sl._layout = Layout::ORIGIN;
	sl._num = 0;
	sl._mode = Locator::Mode::DIRECT;
	return sl;
}

}
