#include "io/dl_json.h"

#include "io/dl_file.h"
#include "io/dl_log.h"

namespace dl::Json
{

	bool g_bJsonLog = true;

void SetLog(bool open)
{
	g_bJsonLog = open;
}

json Parse(std::string_view path_name)
{
	std::ifstream ifs = File::Get(path_name);
	if (!ifs.is_open())
	{
		if(g_bJsonLog)
			log_err("json文件读取失败：{}", path_name);
	}
	try
	{
		json j = json::parse(ifs);
		return j;
	}
	catch (nlohmann::detail::exception& e)
	{
		if (g_bJsonLog)
			log_err("{}解析失败：{}", path_name, e.what());
	}
	return {};
}

json Parse(BufferView buf)
{
	try
	{
#if DL_PLATFORM == DL_PLATFORM_WIN32
		json j = json::parse(buf.data(), buf.data() + buf.size());
#else
        json j = json::parse((char*)buf.data(), (char*)buf.data() + buf.size());
#endif
		return j;
	}
	catch (nlohmann::detail::exception& e)
	{
		if (g_bJsonLog)
			log_err("解析失败：{}", e.what());
	}
	return {};
}

}