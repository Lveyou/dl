#include "dl_mod.h"

#include "base/dl_string.h"

namespace dl
{
ModManager* g_mod;

constexpr std::string_view PATH_NAME_CONFIG = "config.json";

Mod::Mod() :
	_uid{ 0 },
	_name{ "no name" },
	_author{ "unknown" },
	_versionType{ "test" },
	_versionCode{},
	_id{ (size_t)-1},
	_state{ State::ERR }
{

}


bool Mod::_load_config(json& j)
{
	if (!Json::Get(j, "uid", _uid)) return false;
	if (!Json::Get(j, "name", _name)) return false;
	Json::Get(j, "author", _author);
	Json::Get(j, "version_type", _versionType);
	Json::Get(j, "version_code", _versionCode);
	return true;
}

void ModManager::LoadMod(std::string_view path)
{
	_allMod.push_back({});
	Mod& mod = _allMod.back();
	mod._pathRoot = path;

	// 1.读取根配置
	json j = Json::Parse(path);
	if (j.is_null())
	{
		log_warn("配置文件加载失败：{}", path + PATH_NAME_CONFIG);
		return;
	}

	if (!mod._load_config(j))
	{
		log_warn("配置文件解析失败：{}", path + PATH_NAME_CONFIG);
		return;
	}

}

}
