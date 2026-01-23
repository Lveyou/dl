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
#include <cstdint>

namespace dl
{
//------------------------------N op N------------------------
template<typename T, std::size_t N>
constexpr Array<T, N>& operator+=(Array<T, N>& a, const Array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] += b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator+(const Array<T, N>& a, const Array<T, N>& b)
{
	Array<T, N> ret = a;
	return ret += b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator-=(Array<T, N>& a, const Array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] -= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator-(const Array<T, N>& a, const Array<T, N>& b)
{
	Array<T, N> ret = a;
	return ret -= b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator*=(Array<T, N>& a, const Array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] *= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator*(const Array<T, N>& a, const Array<T, N>& b)
{
	Array<T, N> ret = a;
	return ret *= b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator/=(Array<T, N>& a, const Array<T, N>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] /= b[i];
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator/(const Array<T, N>& a, const Array<T, N>& b)
{
	Array<T, N> ret = a;
	return ret /= b;
}

//------------------------------N op 1------------------------
template<typename T, std::size_t N>
constexpr Array<T, N>& operator+=(Array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] += b;
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator+(const Array<T, N>& a, const T& b)
{
	Array<T, N> ret = a;
	return ret += b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator-=(Array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] -= b;
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator-(const Array<T, N>& a, const T& b)
{
	Array<T, N> ret = a;
	return ret -= b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator*=(Array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] *= b;
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator*(const Array<T, N>& a, const T& b)
{
	Array<T, N> ret = a;
	return ret *= b;
}

template<typename T, std::size_t N>
constexpr Array<T, N>& operator/=(Array<T, N>& a, const T& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a[i] /= b;
	return a;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator/(const Array<T, N>& a, const T& b)
{
	Array<T, N> ret = a;
	return ret /= b;
}

//------------------------------取负号------------------------
template<typename T, std::size_t N>
constexpr Array<T, N> operator-(const Array<T, N>& a)
{
	Array<T, N> ret = a;
	for (std::size_t i = 0; i < N; ++i)
		ret[i] = -ret[i];
	return ret;
}

template<typename T, std::size_t N>
constexpr Array<T, N> operator+(const Array<T, N>& a)
{
	Array<T, N> ret = a;
	for (std::size_t i = 0; i < N; ++i)
		ret[i] = +ret[i];
	return ret;
}



}