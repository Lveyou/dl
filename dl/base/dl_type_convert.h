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
#include "base/dl_type_def.h"

namespace dl{
template<typename T, std::size_t N>
constexpr std::array<float, N> toPosition(const std::array<T, N>& a)
{
	std::array<float, N> ret;
	for (std::size_t i = 0; i < N; ++i)
	{
		ret[i] = static_cast<float>(a[i]);
	}
	return ret;
}

//template<typename T, std::size_t N, >
//constexpr std::array<float, N> toPosition(std::initializer_list<T> l)
//{
//	return std::to_array(l);
//	/*static_assert(N == l.size());
//	std::array<float, N> ret;
//	for (std::size_t i = 0; i < N; ++i)
//	{
//		ret[i] = static_cast<float>(a[i]);
//	}
//	return ret;*/
//}

template<typename T, std::size_t N, typename T1, typename ...Args>
constexpr void toArrayImp(std::array<T, N>& arr, const T1& a, Args... args)
{
	arr[N - sizeof...(Args) - 1] = static_cast<T>(a);
	if constexpr (sizeof...(Args) > 0)
		toArrayImp(arr, args...);
}

template<typename T, typename ...Args>
constexpr std::array<T, sizeof...(Args) + 1> toArray(const T& a, Args... args)
{
	std::array<T, sizeof...(Args) + 1> ret;
	toArrayImp(ret, a, args...);
	return ret;
}

template<typename ...Args>
std::array<real, sizeof...(Args)> toPosition(Args... args)
{
	return toArray<real>(args...);
}

//template<typename ...Args>
//constexpr std::array<real, N> toPosition(Args... args)
//{
//	return toArray<real>(args);
//}

}
