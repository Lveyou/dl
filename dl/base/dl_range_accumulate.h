/**
* @file		dl_range_accumulate.h
* @brief	范围累积
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-16
*
* @note		对容器做累积操作，返回一个值
*/
#pragma once

#include <type_traits>

//! 所有元素操作，返回一个值
namespace dl::Accumulate
{
//因为减 和 除是逆操作，其值互反，所以这儿不实现
//标准库的accumulate需要传入初值，这里简化了

//! 求和sum
template<typename C>
constexpr auto Add(const C& container)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	if (container.empty())
		return T{};
	T ret = *container.begin();
	for (auto iter = container.begin() + 1; iter != container.end(); ++iter)
		ret += *iter;
	return ret;
}

//! 求积product
template<typename C>
constexpr auto Mul(const C& container)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	if (container.empty())
		return T{};
	T ret = *container.begin();
	for (auto iter = container.begin() + 1; iter != container.end(); ++iter)
		ret *= *iter;
	return ret;
}
}