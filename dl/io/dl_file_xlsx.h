/**
* @file		dl_file_xlsx.h
* @brief	xlsx文件操作相关
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-26
*
* @note		基于OpenXlsx
*/
#pragma once

#include <string>
#include <vector>

#include "base/dl_vector2.h"

namespace dl::FileXlsx
{


/**
* @brief 读取xlsx文件，拆解为每行
* @param[in] path_name 路径名称
* @retval 如果失败，会输出日志
*
* @note 出于性能考虑不判断是否为utf8编码，而是使用其他函数提前转换
* @note 每行宽度固定
*/
bool Read(std::string_view path_name, Vector2<std::string>& ret);

}