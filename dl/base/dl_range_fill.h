/**
* @file		dl_range_fill.h
* @brief	填充操作
*
*
* @version	1.0
* @author	lveyou
* @date		24-02-09
*
* @note		填充容器，不修改容器大小
*/
#pragma once

//#include <algorithm>
//#include <cmath>
//
//#include "math/dl_algorithm.h"

//! 填充算法（不改变容器大小）
namespace dl::Fill
{
/**
* @brief 填充同一值
*/
template<typename C, typename T>
void Value(C& c, const T& v)
{
	for (auto& iter : c)
		iter = v;
}
/**
* @brief 填充0
*/
template<typename C, typename T>
void Zero(C& c)
{
	for (auto& iter : c)
		iter = 0;
}
/**
* @brief 填充等差数列
*/
template<typename C, typename T>
void Sequence(C& c, const T& a, const T& d = 1)
{
	size_t i = 0;
	for (auto& iter : c)
	{
		iter = a + d * i;
		++i;
	}
}
/**
* @brief 填充array
*/
template<typename T, size_t N>
constexpr Array<T, N> ArrayN(const T& v)
{
	Array<T, N> ret;
	for (size_t i = 0; i < N; ++i)
	{
		ret[i] = v;
	}
	return ret;
}
/**
* @brief 填充array
*/
template<std::size_t N, typename T>
constexpr Array<Size::value_type, N> Size(const T& v)
{
	return ArrayN<Size::value_type, N>(v);
}
/**
* @brief 填充vector
*/
template<typename T>
std::vector<T> VectorN(const T& v, size_t n)
{
	return { n, v };
}

}