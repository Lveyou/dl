/**
* @file		dl_type_convert.h
* @brief	类型转换
*
*
* @version	1.0
* @author	lveyou
* @date		22-08-28
*
* @note		禁止有符号向无符号的转换
*/
#pragma once

#include <array>
#include <initializer_list>

#include "dl_type_def.h"

namespace dl
{
template<typename T1, typename T, std::size_t N>
constexpr std::array<T1, N> toArray(const std::array<T, N>& a)
{
	std::array<T1, N> ret;
	for (std::size_t i = 0; i < N; ++i)
	{
		ret[i] = static_cast<T1>(a[i]);
	}
	return ret;
}

template<typename T, std::size_t N>
constexpr std::array<Position::value_type, N> toPosition(const std::array<T, N>& a)
{
	return toArray<Position::value_type>(a);
}

template<typename T, std::size_t N>
constexpr std::array<Point::value_type, N> toPoint(const std::array<T, N>& a)
{
	return toArray<Point::value_type>(a);
}


template<typename T, std::size_t N, typename T1, typename ...Args>
constexpr void toArrayImp(std::array<T, N>& arr, const T1& a, Args... args)
{
	arr[N - sizeof...(Args) - 1] = static_cast<T>(a);
	if constexpr (sizeof...(Args) > 0)
		toArrayImp(arr, args...);
}

template<typename T, typename T1, typename ...Args>
constexpr std::array<T, sizeof...(Args) + 1> toArray(const T1& a, Args... args)
{
	std::array<T, sizeof...(Args) + 1> ret;
	toArrayImp(ret, a, args...);
	return ret;
}

template<typename ...Args>
std::array<Position::value_type, sizeof...(Args)> toPosition(Args... args)
{
	return toArray<Position::value_type>(args...);
}

template<typename ...Args>
std::array<Point::value_type, sizeof...(Args)> toPoint(Args... args)
{
	return toArray<Point::value_type>(args...);
}


template<typename T, typename ...Args>
constexpr void CheckPositive(const T& a, Args... args)
{
	static_assert(a >= 0);
	CheckPositive(args...);
}

template<typename ...Args>
std::array<Size::value_type, sizeof...(Args)> toSize(Args... args)//, bool check = true)
{
	//CheckPositive(args...);
	return toArray<Size::value_type>(args...);
}

}
