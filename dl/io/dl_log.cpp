#include "dl_log.h"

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
		s += std::format("{}({}): ",
			location.file_name(), location.line());
	}
	s += str;
	if (setting._bStackTrace)
	{
		s += std::to_string(std::stacktrace::current());
	}
	std::cout << s << std::endl;
	OutputDebugString(s.c_str());
	OutputDebugString("\n");
}
#endif


#if (DL_PLATFORM == DL_PLATFORM_LINUX)
void log(std::string_view str)
{
	std::cout << str << std::endl;
}
#endif


}


