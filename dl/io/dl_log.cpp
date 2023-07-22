#include "dl_log.h"

#if (DL_PLATFORM == DL_PLATFORM_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace dl
{
LogSystem* g_log = nullptr;

#if (DL_PLATFORM == DL_PLATFORM_WIN32)
void log(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	const LogSystem::Setting& setting = g_log->GetSetting();
	std::string s;
	if (setting._bSourceLocation)
	{
		s += fmt::format("{}({}): ",
			location.file_name(), location.line());
	}
	s += LogSystem::Level2String(setting._level);
	s += ": ";
	s += str;
	if (setting._bStackTrace)
	{
		s += std::to_string(std::stacktrace::current());
	}
	std::cout << s << std::endl;

	// 转为wstring再输出
	DWORD len = MultiByteToWideChar(CP_UTF8, NULL, s.c_str(), -1, 0, 0);
	std::wstring wcs;
	wcs.resize(len);
	MultiByteToWideChar(CP_UTF8, NULL, s.c_str(), -1, wcs.data(), len);
	wcs.pop_back();

	OutputDebugStringW(wcs.c_str());
	OutputDebugStringW(L"\n");
}


void log_notice0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::NOTICE);
	log(str, location);
	g_log->Pop();
}

void log_warn0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::WARN);
	log(str, location);
	g_log->Pop();
}

void log_err0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::ERR);
	log(str, location);
	g_log->Pop();
}

void log_damage0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::DAMAGE);
	log(str, location);
	g_log->Pop();
}

void log_pause0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::PAUSE);
	log(str, location);
	g_log->Pop();
}

void log_test0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::TEST);
	log(str, location);
	g_log->Pop();
}


void log_info0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::INFO);
	log(str, location);
	g_log->Pop();
}

void log_msg0(std::string_view str, const std::source_location location /*= std::source_location::current()*/)
{
	g_log->PushLevel(LogSystem::Level::MSG);
	log(str, location);
	g_log->Pop();
}
#endif


#if (DL_PLATFORM == DL_PLATFORM_LINUX)
void log(std::string_view str)
{
	std::cout << str << std::endl;
}
#endif




}


