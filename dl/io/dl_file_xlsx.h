/**
* @file		dl_file_xlsx.h
* @brief	xlsx文件操作相关
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-26
*
* @note		基于xlsx
*/
#pragma once

#include <string>

namespace dl::FileXlsx
{


/**
* @brief 读取一个CSV文件，拆解为每行（换行使用\n替代，所有/变为\）
* @param[in] path_name 路径名称
* @retval 如果失败，会输出日志
*
* @note 出于性能考虑不判断是否为utf8编码，而是使用其他函数提前转换
*/
bool Read(std::string_view path_name, Vector2<std::string>& ret)
{
	assert(!ret.IsEmpty());

	std::ifstream ifs = File::Get(path_name, false);
	if (!ifs.is_open())
	{
		log_err("csv文件加载失败：{}", path_name);
		return false;
	}

}

}