/**
* @file		dl_color.h
* @brief	颜色
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-12
*
* @note		基于float类型，4个通道，顺序为 rgba，缩写col
* @note		从书写的角度，32位色RGBA表示0xRRGGBBAA。
* @note		大写A表示0-255，小写a表示0-1.0
*/
#pragma once

#include "math/dl_random.h"
#include "base/dl_range_every.h"
#include "dl_type.h"

namespace dl
{

using Color3F = std::array<float, 3>;

/**
* @brief 创建随机颜色
* @param[in] a 指定透明度
*/
inline Color createColorRandom(float a = 1.0f)
{
	Color ret;
	ret[0] = Random::Float(0_f, 1_f);
	ret[1] = Random::Float(0_f, 1_f);
	ret[2] = Random::Float(0_f, 1_f);
	ret[3] = a;

	return ret;
}

/**
* @brief 创建指定透明度颜色
* @param[in] col 纯色部分
* @param[in] a 指定透明度
*/
constexpr Color createColor(const Color& col, float a = 1.0f)
{
	return { col[0], col[1], col[2], a };
}

/**
* @brief 创建指定透明度颜色
* @param[in] col 纯色部分
* @param[in] a 指定透明度
*/
constexpr Color createColor(const Color3F& rgb, float a = 1.0f)
{
	return { rgb[0], rgb[1], rgb[2], a };
}

/**
* @brief 创建颜色
* @param[in] uint32_t 颜色值
*/
constexpr Color createColor(uint32_t dw_rgba)
{
	//RGBA -> rgba
	return {
		(dw_rgba >> 24 & 255) / 255.0f,
		(dw_rgba >> 16 & 255) / 255.0f,
		(dw_rgba >> 8 & 255) / 255.0f,
		(dw_rgba >> 0 & 255) / 255.0f };
}

/**
* @brief 创建颜色
*/
constexpr Color createColor(uint8_t R, uint8_t G, uint8_t B, uint8_t A)
{
	return { R / 255.0f, G / 255.0f, B / 255.0f, A / 255.0f };
}


/**
* @brief 限制颜色值 到[0, 1]
*/
inline void colorSaturate(Color& col)
{
	Every::Saturate(col);
}

/**
* @brief 反色，不包含透明通道
*/
inline void colorInverse(Color& col)
{
	col = { 1.0f - col[0], 1.0f - col[1], 1.0f - col[2], col[3] };
}

[[nodiscard]]
inline Color colorInverse(const Color& col)
{
	Color ret = col;
	colorInverse(ret);
	return ret;
}

inline bool isColorOpaque(const Color& col)
{
	return col[3] == 1.0f;
}
/**
* @brief 颜色插值
*/
inline Color colorLerp(float cur)
{
	cur *= 6.0f;
	Color col;
	if (cur < 1.0f)
		col = { 1.0f, 0.0f, cur, 1.0f };
	else if (cur < 2.0f)
		col = { 2.0f - cur, 0.0f, 1.0f, 1.0f };
	else if (cur < 3.0f)
		col = { 0.0f, cur - 2.0f, 1.0f, 1.0f };
	else if (cur < 4.0f)
		col = { 0.0f, 1.0f, 4.0f - cur, 1.0f };
	else if (cur < 5.0f)
		col = { cur - 4.0f, 1.0f, 0.0f, 1.0f };
	else
		col = { 1.0f, 6.0f - cur, 0.0f, 1.0f };
	return col;
}

inline Color operator""_c(unsigned long long x)
{
	return createColor((uint32_t)x);
}

//! RGBA专用
namespace RGBA
{
	/**
	* @brief 颜色转为uint32_t颜色
	*/
	constexpr uint32_t Create(const Color& col)
	{
		return (uint32_t(col[0] * 255) << 24)//r
			| (uint32_t(col[1] * 255) << 16)//g
			| (uint32_t(col[2] * 255) << 8)//b
			| (uint32_t(col[3] * 255) << 0);//a
	}

	/**
	* @brief 组合uint32_t颜色
	*/
	constexpr uint32_t Create(uint32_t r, uint32_t g, uint32_t b, uint32_t a)
	{
		return (r << 24) | (g << 16) | (b << 8) | (a << 0);
	}


	/**
	* @brief uint32_t颜色获取A通道
	*/
	constexpr uint32_t GetA(uint32_t dw_col)
	{
		return dw_col & 0x000000ff;
	}
}


//! ABGR专用（请优先使用RGBA，除非你知道你在做什么）
namespace ABGR
{
/**
* @brief 颜色转为uint32_t颜色
*/
constexpr uint32_t Create(const Color& col)
{
	return (uint32_t(col[0] * 255) << 0)//r
		| (uint32_t(col[1] * 255) << 8)//g
		| (uint32_t(col[2] * 255) << 16)//b
		| (uint32_t(col[3] * 255) << 24);//a
}

/**
* @brief 创建颜色
* @param[in] uint32_t ABGR
*/
constexpr Color CreateColor(uint32_t dw)
{
	//ABGR -> rgba
	return {
		(dw >> 0 & 255) / 255.0f,
		(dw >> 8 & 255) / 255.0f,
		(dw >> 16 & 255) / 255.0f,
		(dw >> 24 & 255) / 255.0f };
}

/**
* @brief ABGR颜色获取A通道
*/
constexpr uint32_t GetA(uint32_t dw_col)
{
	return dw_col & 0xff000000;
}

/**
* @brief ABGR颜色获取所有通道
*/
constexpr std::array<uint8_t, 4> GetChannel(uint32_t dw_col)
{
	return {
		(uint8_t)(dw_col >> 24),
		(uint8_t)(dw_col >> 16 & 255),
		(uint8_t)(dw_col >> 8 & 255),
		(uint8_t)(dw_col >> 0 & 255) };
}

/**
* @brief 颜色转为uint32_t颜色
*/
constexpr uint32_t Create(std::array<uint8_t, 4> arr_col)
{
	return ((uint32_t)arr_col[0] << 24)
		| ((uint32_t)arr_col[1] << 16)
		| ((uint32_t)arr_col[2] << 8)
		| ((uint32_t)arr_col[3] << 0);
}
}

//! BGRA专用（请优先使用RGBA，除非你知道你在做什么）
namespace BGRA
{

/**
* @brief 转为ABGR颜色
*/
constexpr uint32_t ToABGR(uint32_t dw_col)
{
	return ((dw_col & 0x000000ff) << 24)
		| (dw_col >> 8);
}

}

//! ARGB专用（请优先使用RGBA，除非你知道你在做什么）
namespace ARGB
{

/**
* @brief 转为ABGR颜色
*/
constexpr uint32_t ToABGR(uint32_t dw_col)
{
	return (dw_col & 0xff00ff00)
		| ((dw_col & 0x00ff0000) >> 16)
		| ((dw_col & 0x000000ff) << 16);
}

}
//! 颜色预定义
namespace ColorDef
{
	constexpr Color NONE = { 0.0f, 0.0f, 0.0f, 0.0f };

	constexpr Color WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };
	constexpr Color BLACK = { 0.0f, 0.0f, 0.0f, 1.0f };
	constexpr Color RED = { 1.0f, 0.0f, 0.0f, 1.0f };
	constexpr Color GREEN = { 0.0f, 1.0f, 0.0f, 1.0f };
	constexpr Color BLUE = { 0.0f, 0.0f, 1.0f, 1.0f };
	constexpr Color YELLOW = { 1.0f, 1.0f, 0.0f, 1.0f };
	constexpr Color PURPLE = { 1.0f, 0.0f, 1.0f, 1.0f };
	constexpr Color CYAN = { 0.0f, 1.0f, 1.0f, 1.0f };

	constexpr Color ORAGEN = { 1.0f, 0.5f, 0.0f, 1.0f };

	constexpr Color DISABLE = { 0.298f, 0.298f, 0.298f, 1.0f };
	constexpr Color TEXT_BG = { 0.0f, 0.0f, 0.0f, 0.5f }; //!< 文本背景，半透明黑色

	constexpr Color FACTOR_GRAY = { 0.299f, 0.587f, 0.114f, 1.0f };//!< 转灰色因子（并不能转成真的灰色，可使用 Sprite::Blend::GRAY）
	
	constexpr Color GRAY = { 0.5f, 0.5f, 0.5f, 1.0f };
	constexpr Color GRAY_LIGHT = { 0.75f, 0.75f, 0.75f, 1.0f };
	constexpr Color GRAY_DARK = { 0.25f, 0.25f, 0.25f, 1.0f };

	constexpr Color CLEAR_SCREEN = { 0.0f, 0.2f, 0.4f, 1.0f };//!< 清屏颜色

	//https://www.color.org/chardata/rgb/BT709.xalter
	constexpr Color AXIS_X = { 0.64f, 0.30f, 0.15f, 1.0f };
	constexpr Color AXIS_Y = { 0.33f, 0.60f, 0.06f, 1.0f };
	constexpr Color AXIS_Z = { 0.03f, 0.10f, 0.79f, 1.0f };
};

/**
* @brief 创建颜色
* @param[in] str 十六进制RGBA
* @retval 失败返回白色
*/
inline Color createColor(std::string_view str)
{
	try
	{
		uint32_t dw = (uint32_t)std::stoul(std::string{ str }, nullptr, 16);
		return createColor(dw);
	}
	catch (...)
	{
		int x = 3;
	}
	return ColorDef::WHITE;
}

}