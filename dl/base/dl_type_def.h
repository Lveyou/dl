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

using real = float;
using Position0 = std::array<real, 0>;
using Position1 = std::array<real, 1>;
using Position2 = std::array<real, 2>;
using Position3 = std::array<real, 3>;
using Position4 = std::array<real, 4>;
using Position = Position2;

using Triangle = std::array<Position, 3>;
using Quad = std::array<Position, 4>;

using real_time = float;
using Color = std::array<float, 4>;

inline constexpr real operator""_r(long double r)
{
	return static_cast<real>(r);
}
inline constexpr real operator""_r(unsigned long long r)
{
	return static_cast<real>(r);
}
inline constexpr real_time operator""_rt(long double r)
{
	return static_cast<real_time>(r);
}
inline constexpr real_time operator""_rt(unsigned long long r)
{
	return static_cast<real_time>(r);
}

template<typename T, typename T1>
constexpr T1 frac(const T& n, const T& d)
{
	return static_cast<T1>(n) / static_cast<T1>(d);
}

template<typename T>
real frac_r(const T& n, const T& d)
{
	return frac<T, real>(n, d);
}
template<typename T>
real_time frac_rt(const T& n, const T& d)
{
	return frac<T, real_time>(n, d);
}


}