/**
* @file		dl_lua.h
* @brief	lua封装
*
*
* @version	1.0
* @author	lveyou
* @date		24-12-23
*
* @note		例如 res/script/、as、mod
*			在 res/script/ui/main.as的脚本，模块名为 mod:ui/main
*/
#pragma once

#include <string>
#include <unordered_map>

#include "dl_io.h"

struct lua_State;
namespace dl
{
class LuaScript
{
public:
	LuaScript();
	~LuaScript();

	bool DoFile(std::string_view path_name);
private:
	lua_State* L;
};

extern LuaScript* g_lua;
}