/**
* @file		dl_type_op.h
* @brief	通用类型运算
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
#include "dl_type_def.h"

namespace dl
{
//------------------------------N op N------------------------
template<typename T, std::size_t N>
constexpr std::array<T, N>& operator+=(std::array<T, N>& a, const std::array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] += b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator+(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret = a;
	return ret += b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator-=(std::array<T, N>& a, const std::array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] -= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator-(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret = a;
	return ret -= b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator*=(std::array<T, N>& a, const std::array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] *= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator*(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret = a;
	return ret *= b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator/=(std::array<T, N>& a, const std::array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] /= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator/(const std::array<T, N>& a, const std::array<T, N>& b)
{
	std::array<T, N> ret = a;
	return ret /= b;
}

//------------------------------N op 1------------------------
template<typename T, std::size_t N>
constexpr std::array<T, N>& operator+=(std::array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] += b;
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator+(const std::array<T, N>& a, const T& b)
{
	std::array<T, N> ret = a;
	return ret += b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator-=(std::array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] -= b;
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator-(const std::array<T, N>& a, const T& b)
{
	std::array<T, N> ret = a;
	return ret -= b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator*=(std::array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] *= b;
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator*(const std::array<T, N>& a, const T& b)
{
	std::array<T, N> ret = a;
	return ret *= b;
}

template<typename T, std::size_t N>
constexpr std::array<T, N>& operator/=(std::array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] /= b;
	return a;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator/(const std::array<T, N>& a, const T& b)
{
	std::array<T, N> ret = a;
	return ret /= b;
}

//------------------------------取负号------------------------
template<typename T, std::size_t N>
constexpr std::array<T, N> operator-(const std::array<T, N>& a)
{
	std::array<T, N> ret = a;
	for (std::size_t i = 0; i < N; ++i)
		ret[i] = -ret[i];
	return ret;
}

template<typename T, std::size_t N>
constexpr std::array<T, N> operator+(const std::array<T, N>& a)
{
	std::array<T, N> ret = a;
	for (std::size_t i = 0; i < N; ++i)
		ret[i] = +ret[i];
	return ret;
}

}