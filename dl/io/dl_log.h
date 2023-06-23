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
#include <source_location>
#ifdef DL_PLATFORM_WIN32
#include <stacktrace>
#include <format>
#endif
#include <stack>

#include "dl_platform.h"

#ifdef DL_PLATFORM_WIN32
#include <windows.h>
#endif

namespace dl
{

class LogSystem
{
public:
	struct Setting
	{
		bool _bSourceLocation	= true;
		bool _bStackTrace		= false;
	};
	LogSystem()
	{
		_stackSetting.push({});
	}
	Setting& GetSetting()
	{
		return _stackSetting.top();
	}
private:
	std::stack<Setting> _stackSetting;
};
extern LogSystem* g_log;
/**
* @brief 输出日志
*/
#ifdef DL_PLATFORM_WIN32
void log(std::string_view str,
	const std::source_location location = std::source_location::current());
#endif

#ifdef DL_PLATFORM_LINUX
void log(std::string_view str);
#endif

}