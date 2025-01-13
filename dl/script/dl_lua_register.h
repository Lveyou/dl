/**
* @file		dl_lua_register.h
* @brief	lua脚本接口注册
*
*
* @version	1.0
* @author	lveyou
* @date		24-12-25
*
* @note		
*/
#pragma once

struct lua_State;
namespace dl
{
	void lua_register_base(lua_State* L);
	void lua_register_system(lua_State* L);
	void lua_register_gfx(lua_State* L);
	void lua_register_ui(lua_State* L);
	void lua_register_factory(lua_State* L);
	void lua_register_all(lua_State* L);

}