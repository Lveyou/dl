/**
* @file		dl_array_simd.h
* @brief	类似std::array<Position, 4>，但便于编译器优化为simd指令
*
*
* @version	1.0
* @author	lveyou
* @date		26-02-05
*
* @note		
*/
#pragma once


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
	constexpr Array<T, 2> Add(size_t i, size_t j) const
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
		size_t i = 0;
		for (auto iter : data)
		{
			x[i] = iter.x;
			++i;
			if (i >= N)
				return;
		}
		i = 0;
		for (auto iter : data)
		{
			y[i] = iter.y;
			++i;
			if (i >= N)
				return;
		}
		for (; i < N; ++i)
			x[i] = {};
		for (; i < N; ++i)
			y[i] = {};
	}
};

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator+=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a.x[i] += b.x;
	for (std::size_t i = 0; i < N; ++i)
		a.y[i] += b.y;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator+(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	return ret += b;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator-=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a.x[i] -= b.x;
	for (std::size_t i = 0; i < N; ++i)
		a.y[i] -= b.y;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator-(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	return ret -= b;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator*=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a.x[i] *= b.x;
	for (std::size_t i = 0; i < N; ++i)
		a.y[i] *= b.y;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator*(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	return ret *= b;
}

template<typename T, std::size_t N>
constexpr ArrayS2<T, N>& operator/=(ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	for (std::size_t i = 0; i < N; ++i)
		a.x[i] /= b.x;
	for (std::size_t i = 0; i < N; ++i)
		a.y[i] /= b.y;
	return a;
}
template<typename T, std::size_t N>
constexpr ArrayS2<T, N> operator/(const ArrayS2<T, N>& a, const Array<T, 2>& b)
{
	ArrayS2<T, N> ret = a;
	return ret /= b;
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