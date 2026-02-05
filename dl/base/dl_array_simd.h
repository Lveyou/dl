/**
* @file		dl_array_simd.h
* @brief	向量化容器
*
*
* @version	1.0
* @author	lveyou
* @date		26-02-05
*
* @note		基于simde库
* @note		经测试，使用此容器替代 Array，在185000个Quad时，帧率为187，提高12%
*/
#pragma once

#include <simde/x86/sse.h>

#define DL_SIMD_OP(op) \
simde__m128 vec_ax = simde_mm_loadu_ps(a.x);\
simde__m128 vec_bx = simde_mm_set1_ps(b.x);\
vec_ax = ##op(vec_ax, vec_bx);\
simde_mm_storeu_ps(ret.x, vec_ax);\
\
simde__m128 vec_ay = simde_mm_loadu_ps(a.y);\
simde__m128 vec_by = simde_mm_set1_ps(b.y);\
vec_ay = ##op(vec_ay, vec_by);\
simde_mm_storeu_ps(ret.y, vec_ay)




namespace dl
{
template<typename T, size_t N>
	requires std::is_arithmetic_v<T>
class ArrayS2
{
public:
	union
	{
		T _data[N * 2];
		struct
		{
			T x[N];
			T y[N];
		};
	};
	

	ArrayS2() = default;

	// slow
	constexpr Array<T, 2> Get(size_t i) const
	{
		return { x[i], y[i] };
	}
	constexpr Array<T, 2> Sum(size_t i, size_t j) const
	{
		Array<T, 2> ret;
		ret[0] = x[i] + x[j];
		ret[1] = y[i] + y[j];
		return ret;
	}
	/*constexpr const Array<T, 2> operator[](size_t i) const
	{
		return { x[i], y[i] };
	}*/

	constexpr ArrayS2(std::initializer_list<Array<T, 2>> data)
	{
		size_t N_LIST = std::size(data);
		for (size_t i = 0; i < N; ++i)
			x[i] = i < N_LIST ? data.x : T{};
		for (size_t i = 0; i < N; ++i)
			y[i] = i < N_LIST ? data.y : T{};
	}
};

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator+=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	a = a + b;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator+(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret;
	DL_SIMD_OP(simde_mm_add_ps);
	return ret;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator-=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	a = a - b;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator-(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret;
	DL_SIMD_OP(simde_mm_sub_ps);
	return ret;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator*=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	a = a * b;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator*(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	DL_SIMD_OP(simde_mm_mul_ps);
	return ret;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator/=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	a = a / b;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator/(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	DL_SIMD_OP(simde_mm_div_ps);
	return ret;
}


template<size_t M = 1, typename T, size_t N>
constexpr ArrayS2<T, N - M> toShorter(const ArrayS2<T, N>& a)
{
	static_assert(M <= N);
	ArrayS2<T, N - M> ret;
	for (size_t i = 0; i < N - M; ++i)
	{
		ret.x[i] = a.x[i];
		ret.y[i] = a.y[i];
	}
	return ret;
}

}