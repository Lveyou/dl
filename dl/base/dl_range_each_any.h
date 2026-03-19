/**
* @file		dl_range_each_any.h
* @brief	范围操作
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-19
*
* @note		对容器每个元素单独的操作（多对多的关系，任意满足）
*/
#pragma once

#include "dl_concept.h"
#include "base/dl_array.h"

//! 多对多遍历操作
namespace dl::EachAny
{

/**
* @brief 任意元素小于返回真
*/
template<typename T, size_t N>
constexpr bool Less(const Array<T, N>& a, const Array<T, N>& b)
{
	for (size_t i = 0; i < N; ++i)
	{
		if (a[i] < b[i])
			return true;
	}
	return false;
}

}