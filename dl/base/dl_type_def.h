/**
* @file		dl_type_def.h
* @brief	通用类型定义
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-16
*
* @note		
*/
#pragma once

#include <array>

namespace dl
{
using Point0 = std::array<int, 0>;
using Point1 = std::array<int, 1>;
using Point2 = std::array<int, 2>;
using Point3 = std::array<int, 3>;
using Point4 = std::array<int, 4>;
using Point = Point2;

using Rect = Point4;

using Point0U = std::array<unsigned, 0>;
using Point1U = std::array<unsigned, 1>;
using Point2U = std::array<unsigned, 2>;
using Point3U = std::array<unsigned, 3>;
using Point4U = std::array<unsigned, 4>;
using PointU = Point2U;

using Size = PointU;
using RectU = Point4U;

using Float = float;
using Position0 = std::array<Float, 0>;
using Position1 = std::array<Float, 1>;
using Position2 = std::array<Float, 2>;
using Position3 = std::array<Float, 3>;
using Position4 = std::array<Float, 4>;
using Position = Position2;
using RectF = Position4;

using Triangle = std::array<Position, 3>;
using Quad = std::array<Position, 4>;

using FloatTime = float;
using Color = std::array<float, 4>;

// 一维使用std::size_t 故不额外定义
using SizeT = std::array<std::size_t, 2>;

inline constexpr Float operator""_f(long double r)
{
	return static_cast<Float>(r);
}
inline constexpr Float operator""_f(unsigned long long r)
{
	return static_cast<Float>(r);
}
inline constexpr FloatTime operator""_ft(long double r)
{
	return static_cast<FloatTime>(r);
}
inline constexpr FloatTime operator""_ft(unsigned long long r)
{
	return static_cast<FloatTime>(r);
}

//! 提前支持标准库写法，不过clang必须带下划线
#pragma warning(disable:4455)
//inline constexpr std::size_t operator""_z(unsigned long long i)
//{
//	return static_cast<std::size_t>(i);
//}
inline constexpr std::size_t operator""_zu(unsigned long long i)
{
	return static_cast<std::size_t>(i);
}

template<typename T, typename T1>
constexpr T1 frac(const T& n, const T& d)
{
	return static_cast<T1>(n) / static_cast<T1>(d);
}

template<typename T>
Float frac_r(const T& n, const T& d)
{
	return frac<T, Float>(n, d);
}
template<typename T>
FloatTime frac_rt(const T& n, const T& d)
{
	return frac<T, FloatTime>(n, d);
}


}