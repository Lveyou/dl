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
#include <stack>

#include "dl_platform.h"

#if (DL_PLATFORM == DL_PLATFORM_WIN32)
#include <stacktrace>
#endif

#include <fmt/format.h>

namespace dl
{

constexpr std::array<std::string_view, 9> DL_LOG_SYSTEM_LEVLE_NAME = {
	"pause", "test", "info", "msg", "notice", "warn", "err", "damage"
};


class LogSystem
{
public:
	enum class Level
	{
		PAUSE,
		TEST,
		INFO,
		MSG,
		NOTICE,
		WARN,
		ERR,
		DAMAGE
	};
	struct Setting
	{
		Level _level			= Level::INFO;
		bool _bSourceLocation	= true;
		bool _bStackTrace		= false;
	};
	LogSystem()
	{
		_stackSetting.push({});
	}

	//! 返回当前设置
	Setting& GetSetting()
	{
		return _stackSetting.top();
	}

	//! 入栈设置
	void Push(const Setting& setting)
	{
		_stackSetting.push(setting);
	}

	//! 入栈设置
	void PushLevel(Level level)
	{
		Setting setting = GetSetting();
		setting._level = level;
		_stackSetting.push(setting);
	}

	//! 出栈设置
	void Pop()
	{
		_stackSetting.pop();
	}

	/**
	* @brief 日志等级转字符串
	*/
	static std::string_view Level2String(Level level)
	{
		size_t index = (size_t)level;
		if (index >= DL_LOG_SYSTEM_LEVLE_NAME.size())
			return "NONE";
		return DL_LOG_SYSTEM_LEVLE_NAME[index];
	}
private:
	std::stack<Setting> _stackSetting;
};
extern LogSystem* g_log;


/**
* @brief 输出日志
*/
#if (DL_PLATFORM == DL_PLATFORM_WIN32)
void log(std::string_view str,
	const std::source_location location = std::source_location::current());
#endif

#if (DL_PLATFORM == DL_PLATFORM_LINUX)
void log(std::string_view str);
#endif

void log_pause(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::PAUSE);
	log(str);
	g_log->Pop();
}

void log_test(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::TEST);
	log(str);
	g_log->Pop();
}

void log_info(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::INFO);
	log(str);
	g_log->Pop();
}

void log_msg(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::MSG);
	log(str);
	g_log->Pop();
}

void log_notice(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::NOTICE);
	log(str);
	g_log->Pop();
}

void log_warn(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::WARN);
	log(str);
	g_log->Pop();
}

void log_err(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::ERR);
	log(str);
	g_log->Pop();
}

void log_damage(std::string_view str)
{
	g_log->PushLevel(LogSystem::Level::DAMAGE);
	log(str);
	g_log->Pop();
}

}