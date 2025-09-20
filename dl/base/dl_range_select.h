/**
* @file		dl_range_select.h
* @brief	范围操作
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-22
*
* @note		从容器选择最符合的一个元素
*/
#pragma once

#include <limits>
#include <vector>
#include <numeric>
#include <type_traits>
//! 容器选择操作
namespace dl::Select
{
/**
* @brief 返回容器最大值
* @param[in] container 操作的容器
* @retval 为空时，返回类型的最小值
*/
template<typename C>
constexpr auto Max(const C& container)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	T ret = std::numeric_limits<T>::lowest();
	for (auto& iter : container)
	{
		ret = (std::max)(ret, iter);
	}
	return ret;
}
/**
* @brief 返回容器最小值
* @param[in] container 操作的容器
* @retval 为空时，返回类型的最大值
*/
template<typename C>
constexpr auto Min(const C& container)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	T ret = (std::numeric_limits<T>::max)();
	for (auto& iter : container)
	{
		ret = (std::min)(ret, iter);
	}
	return ret;
}
/**
* @brief 返回容器最大值
* @param[in] container 操作的容器
*/
template<typename C, typename F>
constexpr auto Max(const C& container, F func)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	using T1 = decltype(func(T{}));
	T1 ret = (std::numeric_limits<T1>::min)();
	for (auto& iter : container)
	{
		ret = (std::max)(ret, func(iter));
	}
	return ret;
}
/**
* @brief 返回容器最小值
* @param[in] container 操作的容器
*/
template<typename C, typename F>
constexpr auto Min(const C& container, F func)
{
	using V = std::decay_t<decltype(container)>;
	using T = typename V::value_type;
	using T1 = decltype(func(T{}));
	T1 ret = (std::numeric_limits<T1>::max)();
	for (auto& iter : container)
	{
		ret = (std::min)(ret, func(iter));
	}
	return ret;
}


/**
* @brief 获取容器元素，如果小了，就扩容
* @attention 对引用取地址，并非原本引用对象的地址
* @attention resize可能导致重分配内存，但不会修改旧元素值
*/
template<typename T>
T& CreateIfEmpty(std::vector<T>& vec, std::size_t n)
{
	if (n >= vec.size())
		vec.resize(n + 1);
	return vec[n];
}

/**
* @brief 获取容器元素，如果小了，就扩容
*/
template<typename T>
T* CreateIfEmpty(std::vector<T>* vec, std::size_t n)
{
	if (n >= vec->size())
		vec->resize(n + 1);
	return &(*vec)[n];
}
/**
* @brief 获取容器元素，如果小了，就扩容
*/
template<typename T>
T& CreateIfEmpty(std::vector<std::vector<T>>& vec, std::size_t n0, std::size_t n1)
{
	if (n0 >= vec.size())
		vec.resize(n0 + 1);
	return CreateIfEmpty(vec[n0], n1);
}
}