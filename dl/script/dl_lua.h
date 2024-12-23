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

#include <angelscript.h>

#include "dl_io.h"

namespace dl
{
class LuaScript
{
public:
	LuaScript() {}
	~LuaScript() {}
private:
};

extern LuaScript* g_lua;
}