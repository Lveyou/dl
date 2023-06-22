/**
* @file		dl_log.h
* @brief	日志系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-22
*
* @note
*/
#pragma once

#include <string_view>
#include <iostream>

namespace dl
{
/**
* @brief 输出日志
*/
void log(std::string_view str)
{
	std::cout << str << std::endl;
}

}