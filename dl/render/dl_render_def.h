/**
* @file		dl_action_color.h
* @brief	颜色变化动作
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
	// 纹理必须是正方形
	constexpr unsigned SIZE_TEXTURE_2D = 4096;
	constexpr Size SIZE_TEXTURE_2D_SIZE = { SIZE_TEXTURE_2D, SIZE_TEXTURE_2D };
	constexpr size_t NUM_MIPMAP_2D = 4;
};
