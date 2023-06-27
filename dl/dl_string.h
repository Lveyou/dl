/**
* @file		dl_string.h
* @brief	字符串相关
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-23
*
* @note
*/
#pragma once
#include <array>
#include <string>

#include <fmt/core.h>

namespace dl
{
/**
* @brief array通用toString
*/
template<typename T, size_t N>
std::string to_string(const std::array<T, N>& arr, std::string_view delimiter = ", ")
{
	static_assert(N != 0);
	std::string ret;
	for (size_t i = 0; i < N - 1; ++i)
	{
		ret += std::to_string(arr[i]);
		ret += delimiter;
	}
	ret += std::to_string(arr[N - 1]);
	return ret;
}

/**
* @brief 对2维string进行排版（保证列对齐）
* @note 例如：a,  bcde,  cd
*/
template<size_t W, size_t H>
std::array<std::string, H> to_string(const std::array<std::array<std::string, W>, H>& arr)
{
	//每一列得到一个最大宽度
	std::array<size_t, W> mul_col{};
	for (size_t j = 0; j < H; ++j)
	{
		for (size_t i = 0; i < W; ++i)
		{
			if (arr[j][i].size() > mul_col[i])
				mul_col[i] = arr[j][i].size();
		}
	}
	//合并每行
	std::array<std::string, H> ret;
	for (size_t i = 0; i < W; ++i)
	{
		std::string fmt = std::string("{:<") + std::to_string(mul_col[i] + 1) + "}";
		for (size_t j = 0; j < H; ++j)
		{
			ret[j] += fmt::vformat(fmt, fmt::make_format_args(arr[j][i]));
		}
	}
	return ret;
}

//#if (DL_PLATFORM == DL_PLATFORM_WIN32)
///**
//* @brief array的format特化
//* @note 
//*/
//template<typename T, size_t N, typename CharT>
//struct std::formatter<std::array<T, N>, CharT> : std::formatter<std::string, CharT>
//{
//	template <typename FormatParseContext>
//	auto parse(FormatParseContext& pc)
//	{
//		return pc.end();
//	}
//
//	template<typename FormatContext>
//	auto format(array<T, N> t, FormatContext& fc)
//	{
//		if constexpr (N == 2)
//			return std::formatter<std::string, CharT>::format(
//				std::format("{}, {}", t[0], t[1]), fc);
//		if constexpr (N == 3)
//			return std::formatter<std::string, CharT>::format(
//				std::format("{}, {}, {}", t[0], t[1], t[2]), fc);
//		if constexpr (N == 4)
//			return std::formatter<std::string, CharT>::format(
//				std::format("{}, {}, {}, {}", t[0], t[1], t[2], t[3]), fc);
//	}
//};
//#endif
}