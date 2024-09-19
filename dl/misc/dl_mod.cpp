#include "dl_mod.h"


namespace dl
{

constexpr std::string_view PATH_NAME_CONFIG = "config.json";

Mod::Mod() :
	_name{ "no name" },
	_author{ "unknown" },
	_versionType{"test"},
	_versionCode{}
{

}


bool Mod::_load_config(json& j)
{
	if (!Json::Get(j, "name", _name)) return false;
	Json::Get(j, "author", _author);
	Json::Get(j, "version_type", _versionType);
	Json::Get(j, "version_code", _versionCode);
	return true;
}

void ModManager::LoadMod(std::string_view path)
{
	// 1.读取根配置
	json j = Json::Parse(path);
	if (j.is_null())
	{
		log_err("配置文件加载失败：{}", path + PATH_NAME_CONFIG);
		return;
	}

	Mod mod;
	if (!mod._load_config(j))
	{
		log_err("配置文件解析失败：{}", path + PATH_NAME_CONFIG);
		return;
	}
}

}
