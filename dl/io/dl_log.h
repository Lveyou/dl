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

#include <string>
#include <iostream>
#include <stack>
#include <array>
#include <mutex>

#include "system/dl_platform.h"

#if ((DL_PLATFORM == DL_PLATFORM_WIN32)/* || (DL_PLATFORM == DL_PLATFORM_LINUX)*/)
#include <stacktrace>
#include <source_location>
#endif

#include <fmt/format.h>

namespace dl
{
constexpr std::array<std::string_view, 9> DL_LOG_SYSTEM_LEVLE_NAME = {
	"damage", "err", "warn", "notice", "msg", "info", "test", "pause",
};

//! 日志系统
class LogSystem
{
public:
	//! 日志等级 越小越严重
	enum class Level
	{
		DAMAGE,
		ERR,
		WARN,
		NOTICE,
		MSG,
		INFO,
		TEST,
		PAUSE,
	};
	struct Setting
	{
		Level _level			= Level::INFO;
		bool _bSourceLocation	= true;
		bool _bTimeStamp		= true;
		bool _bStackTrace		= false;
	};
	LogSystem();

	//! 返回当前设置
	const Setting& GetSetting()
	{
		_mutexSetting.lock();
		Setting& ret = _stackSetting.top();
		_mutexSetting.unlock();
		return ret;
	}
	/**
	* @brief 设置日志文件路径（非线程安全）
	* @param[in] path 日志文件夹（为空时不生成）
	* @param[in] name 日志名（为空时自动取名）
	* @note 允许在Engine::Init之前调用
	*/
	void SetLogFile(std::string_view path, std::string_view name = {});
	std::string GetLogFile()
	{
		return _logFile;
	}
	/**
	* @brief 设置日志输出等级
	* @param[in] level 限制等级 大于自己不输出
	* @note 必须调用PopLevelLimit出栈
	*/
	void PushLevelLimit(Level level)
	{
		_mutexLevel.lock();
		_stackLevel.push(level);
	}
	void PopLevelLimit()
	{ 
		_stackLevel.pop();
		_mutexLevel.unlock();
	}
	bool IsLevelLimit(Level level)
	{
		_mutexLevel.lock();
		bool ret = level > _stackLevel.top();
		_mutexLevel.unlock();
		return ret;
	}

	//! 检查等级是否可以弹窗（小于等于自己）
	bool IsLevelMsgBox(Level level)
	{
		return level <= _levelMsgBox;
	}
	//! 设置弹窗等级（小于等于自己才弹，越小越严重）
	void SetLevelMsgBox(Level level)
	{
		_levelMsgBox = level;
	}

	
	/**
	* @brief 入栈设置
	* @param[in] setting 设置
	* @note 必须调用Pop出栈设置
	*/
	void Push(const Setting& setting)
	{
		_mutexSetting.lock();
		_stackSetting.push(setting);
	}

	/**
	* @brief 入栈设置
	* @param[in] level 等级
	* @note 必须调用Pop出栈设置
	*/
	void PushLevel(Level level)
	{
		Setting setting = GetSetting();
		setting._level = level;
		Push(setting);
	}

	//! 出栈设置
	void Pop()
	{
		_stackSetting.pop();
		_mutexSetting.unlock();
	}

	std::mutex& GetMutex() { return _mutexOutput; }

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
	std::stack<Level> _stackLevel;
	Level _levelMsgBox;// 弹窗等级
	static std::string _logFile;// 日志文件夹（为空时不生成）
	std::recursive_mutex _mutexSetting;// 当前设置锁
	std::recursive_mutex _mutexLevel; // level锁
	std::mutex _mutexOutput; // 输出锁
};
extern LogSystem* g_log;
//! 日志打印限制
class LogLimit
{
public:
	//! 默认为最高等级，用于屏蔽消息输出
	LogLimit(LogSystem::Level level = LogSystem::Level::DAMAGE)
	{
		g_log->PushLevelLimit(level);
	}
	~LogLimit()
	{
		g_log->PopLevelLimit();
	}
};
//! 日志打开调用堆栈
class LogStackTrack
{
public:
	LogStackTrack(bool open = true)
	{
		LogSystem::Setting s = g_log->GetSetting();
		s._bStackTrace = open;
		g_log->Push(s);
	}
	~LogStackTrack()
	{
		g_log->Pop();
	}
};

/**
* @brief 输出日志
*/
inline void log_easy(std::string_view str)
{
	printf("%s", str.data()); // printf线程安全
	//std::cout << str << std::endl;
}

#if ((DL_PLATFORM == DL_PLATFORM_WIN32)/* || (DL_PLATFORM == DL_PLATFORM_LINUX)*/)
//void log_imp(std::string_view str, const std::source_location location = std::source_location::current());


void log_pause0(std::string_view str, const std::source_location location = std::source_location::current());
void log_test0(std::string_view str, const std::source_location location = std::source_location::current());
void log_info0(std::string_view str, const std::source_location location = std::source_location::current());
void log_msg0(std::string_view str, const std::source_location location = std::source_location::current());
void log_notice0(std::string_view str, const std::source_location location = std::source_location::current());
void log_warn0(std::string_view str, const std::source_location location = std::source_location::current());
void log_err0(std::string_view str, const std::source_location location = std::source_location::current());
void log_damage0(std::string_view str, const std::source_location location = std::source_location::current());

//! 以当前设置输出
void log(std::string_view str, const std::source_location location = std::source_location::current());

void log_err0(const std::exception& e, const std::source_location location = std::source_location::current());
void log_err0(const std::system_error& e, const std::source_location location = std::source_location::current());

#define log_(...) log(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_pause(...) log_pause0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_test(...) log_test0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_info(...) log_info0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_msg(...) log_msg0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_notice(...) log_notice0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_warn(...) log_warn0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_err(...) log_err0(fmt::format(__VA_ARGS__), std::source_location::current())
#define log_damage(...) log_damage0(fmt::format(__VA_ARGS__), std::source_location::current())


#else

void log(std::string_view str);

inline void log_pause0(std::string_view str) { log(str); }
inline void log_test0(std::string_view str) { log(str); }
inline void log_info0(std::string_view str) { log(str); }
inline void log_msg0(std::string_view str)  { log(str); }
inline void log_notice0(std::string_view str)  { log(str); }
inline void log_warn0(std::string_view str) { log(str); }
inline void log_err0(std::string_view str) { log(str); }
inline void log_damage0(std::string_view str)  { log(str); }

void log_err0(const std::exception& e);
void log_err0(const std::system_error& e);

#define log_(...) log(fmt::format(__VA_ARGS__))
#define log_pause(...) log_pause0(fmt::format(__VA_ARGS__))
#define log_test(...) log_test0(fmt::format(__VA_ARGS__))
#define log_info(...) log_info0(fmt::format(__VA_ARGS__))
#define log_msg(...) log_msg0(fmt::format(__VA_ARGS__))
#define log_notice(...) log_notice0(fmt::format(__VA_ARGS__))
#define log_warn(...) log_warn0(fmt::format(__VA_ARGS__))
#define log_err(...) log_err0(fmt::format(__VA_ARGS__))
#define log_damage(...) log_damage0(fmt::format(__VA_ARGS__))
#endif







}