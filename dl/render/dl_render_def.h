/**
* @file		dl_render_def.h
* @brief	绘图相关常量定义
*
*
* @version	1.0
* @author	lveyou
* @date		24-01-25
*
*/
#pragma once

#include "base/dl_type_def.h"

namespace dl
{
	//! 请勿随意修改，当你不清楚原理的时候
	constexpr unsigned SIZE_TEXTURE_2D = 4096; // 纹理大小
	constexpr Size SIZE_TEXTURE_2D_SIZE = { SIZE_TEXTURE_2D, SIZE_TEXTURE_2D };
	constexpr size_t NUM_MIPMAP_2D = 8; // mipmap数 8（不影响tile缝隙）
	constexpr unsigned SIZE_SPRITE_BORDER = 8; // 精灵边界大小（防止缩放导致边缘错误）8
	constexpr unsigned SIZE_TEXTURE_PACK_DH = 2; // 动态装箱误差值
};
