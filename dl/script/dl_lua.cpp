#include "dl_lua.h"

#define LUA_USE_APICHECK
#include <lua.hpp>

#include "dl_lua_register.h"

namespace dl
{
	LuaScript* g_lua;

	LuaScript::LuaScript()
	{
		L = luaL_newstate();
		luaL_openlibs(L);

		lua_register_base(L);
		lua_register_system(L);
		lua_register_gfx(L);
	}

	LuaScript::~LuaScript()
	{
		lua_close(L);
	}

	bool LuaScript::DoFile(std::string_view path_name)
	{
		int ret = luaL_dofile(L, path_name.data());
		if (ret)
		{
			log_err("lua 执行失败：[{}]：{}", path_name, lua_tostring(L, -1));
			return false;
		}
		return true;
	}

}