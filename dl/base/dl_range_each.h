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
//! 多对多遍历操作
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
* @brief 取两者最大值为新元素
* @note 类型长度一致，所以用array
*/
template<typename T, size_t N>
std::array<T, N> Max(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = (std::max)(a[i], b[i]);
	}
	return ret;
}
/**
* @brief 限制元素到 前闭后开区间（过大自动减1）
* @note 不能是浮点型，闭区间请用Clamp
*/
template<IsInteger T, size_t N>
void Limit(std::array<T, N>& a, const std::array<T, N>& min, const std::array<T, N>& max)
{
	for (size_t i = 0; i < N; ++i)
	{
		if (a[i] < min[i])
			a[i] = min[i];
		else if (a[i] >= max[i])
			a[i] = max[i] - 1;
	}
}

template<IsInteger T, size_t N>
[[nodiscard]]
std::array<T, N> Limit(const std::array<T, N>& a, const std::array<T, N>& min, const std::array<T, N>& max)
{
	std::array<T, N> ret = a;
	Limit(ret, min, max);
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

/**
* @brief 浮点数求模
*/
template<typename T, size_t N>
std::array<T, N> FMod(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = std::fmod(a[i], b[i]);
	}
	return ret;
}

/**
* @brief 判断两个容器 每个元素都满足条件
* @param[in] container0 操作的容器
* @param[in] container1 操作的容器
* @param[in] func 条件
*/
template<typename C0, typename C1, typename F>
bool Yes(const C0& container0, const C1& container1, F func)
{
	if (container0.size() != container1.size())
		return false;
	auto iter0 = container0.begin();
	auto iter1 = container1.begin();
	while (iter0 != container0.end())
	{
		if (!func(*iter0, *iter1))
			return false;
		++iter0;
		++iter1;
	}
	return true;
}

/**
* @brief 克隆容器到另一个
* @param[in] tar 目标容器
* @param[in] src 源容器
* @note tar会调整至src大小
*/
template<typename C0, typename C1>
void Clone(C1& tar, const C0& src)
{
	tar.resize(src.size());
	auto iter0 = src.begin();
	auto iter1 = tar.begin();
	while (iter0 != src.end())
	{
		*iter1++ = *iter0++;
	}
}

/**
* @brief 复制容器
* @param[in] tar 目标容器
* @param[in] src 源容器
* @note tar不会修改大小
*/
template<typename C0, typename C1>
void Copy(C1& tar, const C0& src)
{
	std::size_t num = (std::min)(tar.size(), src.size());
	auto iter0 = src.begin();
	auto iter1 = tar.begin();
	while (num--)
	{
		*iter1++ = *iter0++;
	}
}


}