/**
* @file		dl_type_create.h 
* @brief	类型创建
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-02
*
* @note		
*/
#pragma once

#include <cmath>
#include <string>
#include <optional>

#include "dl_type_def.h"
#include "dl_type_convert.h"
#include "dl_type_op.h"
#include "base/dl_concept.h"

namespace dl
{

//------------------------Quad----------------------
/**
 * @brief 四边形参数设置
 * @note 按从上到下顺序应用
 */
struct QuadParam
{
	Size _size;			// 原始大小
	Position _anchor;	// 锚点位置
	float _scaleX = 1.0f;// X缩放比例
	float _scaleY = 1.0f;// Y缩放比例
	float _rotate = 0.0f;// 旋转角度
	bool _filpX = false;// 是否在X轴翻转
	bool _filpY = false;// 是否在Y轴翻转
	// 以下覆盖上面的值
	std::string _exAnchor;// 不为空则计算锚点
	std::optional<float> _exScale;
};

/**
* @brief 创建一个Quad
*/
inline constexpr Quad createQuad(const Position& p0, const Position& p1, const Position& p2, const Position& p3)
{
#if DL_NOT_USE_ARRAY_S
	return { p0, p1, p2, p3 };
#else
	Quad ret;
	ret.x[0] = p0[0];
	ret.x[1] = p1[0];
	ret.x[2] = p2[0];
	ret.x[3] = p3[0];

	ret.y[0] = p0[1];
	ret.y[1] = p1[1];
	ret.y[2] = p2[1];
	ret.y[3] = p3[1];
	return ret;
#endif
}

/**
* @brief 创建一个Quad，通过左上角和右下角的坐标
* @param[in] lt 左上角坐标
* @param[in] rb 右下角坐标
*/
inline constexpr Quad createQuad(const Position& lt, const Position& rb)
{
#if DL_NOT_USE_ARRAY_S
	return { lt, {rb[0], lt[1]}, rb, {lt[0], rb[1]} };
#else
	Quad ret;
	ret.x[0] = lt[0];
	ret.x[1] = rb[0];
	ret.x[2] = rb[0];
	ret.x[3] = lt[0];

	ret.y[0] = lt[1];
	ret.y[1] = lt[1];
	ret.y[2] = rb[1];
	ret.y[3] = rb[1];
	return ret;
#endif
}

inline constexpr Quad createQuad(const Rect& rect)
{
	return createQuad(toPosition(rect[0], rect[1]), toPosition(rect[2], rect[3]));
}

inline constexpr Quad createQuad(const RectF& rect)
{
	return createQuad({ rect[0], rect[1] }, { rect[2], rect[3] });
}
/**
* @brief 创建一个Quad，通过两点和线条宽度
*/
inline Quad createQuad(const Position& p0, const Position& p1, Float d)
{
	Float at = atan2f(p1[1] - p0[1], p1[0] - p0[0]);

	Float dy = d * cosf(at) / 2_f;
	Float dx = d * sinf(at) / 2_f;
#if DL_NOT_USE_ARRAY_S
	return{
		p0 + Position{dx, -dy},
		p1 + Position{dx, -dy},
		p1 + Position{-dx, dy},
		p0 + Position{-dx, dy} };
#else
	Quad ret;
	ret.x[0] = p0[0] + dx;
	ret.x[1] = p1[0] + dx;
	ret.x[2] = p1[0] - dx;
	ret.x[3] = p0[0] - dx;
	ret.y[0] = p0[1] - dy;
	ret.y[1] = p1[1] - dy;
	ret.y[2] = p1[1] + dy;
	ret.y[3] = p0[1] + dy;
	return ret;
#endif
}

/**
* @brief 创建一个Quad，可选依据大小居中
* @param[in] size 大小
*/
template<IsBase T>
constexpr Quad createQuad(T size, bool center = true)
{
#if DL_NOT_USE_ARRAY_S
	if (center)
	{
		Float size_half = (Float)size / 2_f;
		return { Position{-size_half, -size_half}, Position{ size_half, -size_half },
			Position{size_half, size_half}, Position{-size_half, size_half} };
	}
	else
	{
		return { Position{}, Position{(Float)size, 0},
			Position{(Float)size, (Float)size}, Position{0, (Float)size} };
	}
#else
	if (center)
	{
		Float size_half = (Float)size / 2_f;
		Quad ret;
		ret.x[0] = -size_half;
		ret.x[1] = size_half;
		ret.x[2] = size_half;
		ret.x[3] = -size_half;
		ret.y[0] = -size_half;
		ret.y[1] = -size_half;
		ret.y[2] = size_half;
		ret.y[3] = size_half;
		return ret;
	}
	else
	{
		Quad ret;
		ret.x[0] = 0;
		ret.x[1] = (Float)size;
		ret.x[2] = (Float)size;
		ret.x[3] = 0;
		ret.y[0] = 0;
		ret.y[1] = 0;
		ret.y[2] = (Float)size;
		ret.y[3] = (Float)size;
		return ret;
	}
#endif
}


/**
* @brief 创建一个Quad，可选依据大小居中
* @param[in] size 大小
*/
inline constexpr Quad createQuad(Position size, bool center = true)
{
#if DL_NOT_USE_ARRAY_S
	if (center)
	{
		Float w_half = size[0] / 2.0f;
		Float h_half = size[1] / 2.0f;
		return { Position{-w_half, -h_half}, Position{ w_half, -h_half }, Position{w_half, h_half}, Position{-w_half, h_half} };
	}
	else
	{
		return { Position{}, Position{size[0], 0}, Position{size[0], size[1]}, Position{0, size[1]} };
	}
#else
	if (center)
	{
		Float w_half = size[0] / 2.0f;
		Float h_half = size[1] / 2.0f;
		Quad ret;
		ret.x[0] = -w_half;
		ret.x[1] = w_half;
		ret.x[2] = w_half;
		ret.x[3] = -w_half;
		ret.y[0] = -h_half;
		ret.y[1] = -h_half;
		ret.y[2] = h_half;
		ret.y[3] = h_half;
		return ret;
	}
	else
	{
		Quad ret;
		ret.x[0] = 0;
		ret.x[1] = size[0];
		ret.x[2] = size[0];
		ret.x[3] = 0;
		ret.y[0] = 0;
		ret.y[1] = 0;
		ret.y[2] = size[1];
		ret.y[3] = size[1];
		return ret;
	}
#endif
}

/**
* @brief 创建一个Quad，可选依据大小居中
* @param[in] size 大小
*/
constexpr Quad createQuad(Size size, bool center = true)
{
	return createQuad(toPosition(size), center);
}

/**
* @brief 创建一个Quad，根据参数
* @param[in] size 大小
*/
Quad createQuad(const QuadParam& param);

//------------------------Rect----------------------
/**
* @brief 创建一个Rect，依据大小
* @param[in] size 大小
*/
constexpr Rect createRect(const Size& size)
{
	return { 0, 0, (int)size[0], (int)size[1] };
}
/**
* @brief 创建一个Rect，依据左上角和大小
* @param[in] lt 左上角
* @param[in] size 大小
*/
constexpr Rect createRect(const Point& lt, const Size& size)
{
	return { lt[0], lt[1], lt[0] + (int)size[0], lt[1] + (int)size[1] };
}
/**
* @brief 创建一个Rect，依据左上角和右下角
* @param[in] lt 左上角
* @param[in] rb 右下角
*/
constexpr Rect createRect(const Point& lt, const Point& rb)
{
	return { lt[0], lt[1], rb[0], rb[1] };
}

//------------------------RectU----------------------
/**
* @brief 创建一个RectU，依据大小
* @param[in] size 大小
*/
constexpr RectU createRectU(const Size& size)
{
	return { 0, 0, size[0], size[1] };
}
/**
* @brief 创建一个正方形RectU，依据大小
* @param[in] size 大小
*/
constexpr RectU createRectU(unsigned size)
{
	return { 0, 0, size, size };
}
/**
* @brief 创建一个Rect，依据左上角和大小
* @param[in] lt 左上角
* @param[in] size 大小
*/
constexpr RectU createRectU(const PointU& lt, const Size& size)
{
	return { lt[0], lt[1], lt[0] + size[0], lt[1] + size[1] };
}

//------------------------RectF----------------------
/**
* @brief 创建一个Rect，依据左上角和大小
* @param[in] lt 左上角
* @param[in] size 大小
*/
constexpr RectF createRectF(const Position& lt, const Position& size)
{
	return { lt[0], lt[1], lt[0] + size[0], lt[1] + size[1] };
}


}
