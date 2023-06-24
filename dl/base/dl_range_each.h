/**
* @file		dl_range_each.h
* @brief	范围操作
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-22
*
* @note		对容器每个元素单独的操作（多对多的关系）
*/
#pragma once

#include "dl_concept.h"

namespace dl::Each
{
/**
* @brief 取两者最小值为新元素
* @note 类型长度一致，所以用array
*/
template<typename T, size_t N>
std::array<T, N> Min(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = (std::min)(a[i], b[i]);
	}
	return ret;
}

/**
* @brief 限制元素到 前闭后开区间（过大自动减1）
* @note 不能是浮点型
*/
template<IsInteger T, size_t N>
std::array<T, N> Limit(const std::array<T, N>& a, const std::array<T, N>& b, const std::array<T, N>& c)
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		if (a[i] < b[i])
			ret[i] = b[i];
		else if (a[i] >= c[i])
			ret[i] = c[i] - 1;
		else
			ret[i] = a[i];
	}
	return ret;
}

/**
* @brief 每个元素都小于返回真
* @note 类型长度一致，所以用array
*/
template<typename T, size_t N>
constexpr bool Less(const std::array<T, N>& a, const std::array<T, N>& b)
{
	for (size_t i = 0; i < N; ++i)
	{
		if (!(a[i] < b[i]))
			return false;
	}
	return true;
}
/**
* @brief 线性插值
* @param[in] a 容器a
* @param[in] b 容器b
* @param[in] t 系数
*/
template<IsReal T, size_t N>
std::array<T, N> Lerp(const std::array<T, N>& a, const std::array<T, N>& b, T t)
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = std::lerp(a[i], b[i], t);
	}
	return ret;
}

/**
* @brief 传入2个容器，对每个元素进行线性插值
* @param[in] a 容器a
* @param[in] b 容器b
* @param[in] t 系数
* @param[in] func 对结果的操作（比如round)
*/
template<typename T, size_t N, IsReal R>
std::array<T, N> Lerp(const std::array<T, N>& a, const std::array<T, N>& b, R t, R(*func)(R))
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = (T)func(std::lerp((R)a[i], (R)b[i], t));
	}
	return ret;
}
}