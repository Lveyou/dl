/**
* @file		dl_layout.h
* @brief	布局定义
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-21
*
* @note		3维空间走向
*/
#pragma once

#include "base/dl_string.h"

namespace dl
{
enum class Layout
{
	X,		//!< x轴移动
	Y,		//!< y轴移动
	XY,		//!< xy同时移动
	ORIGIN,	//!< 不变位置（主要为了简化计算）
};

inline Layout String2Layout(std::string_view str)
{
	if (String::EqualToLower(str, "x"))
		return Layout::X;
	if (String::EqualToLower(str, "y"))
		return Layout::Y;
	if (String::EqualToLower(str, "xy"))
		return Layout::XY; 
	if (String::EqualToLower(str, "origin"))
		return Layout::ORIGIN;
	log_err("未知布局格式：{}", str);
	return Layout::X;
}

}
