#include "dl_lua_register.h"

#include "dl_io.h"
#include "render/dl_graphics.h"
#include "system/dl_system.h"
#include "script/dl_lua.h"
#include "ui/dl_ui_manager.h"
#include "render/dl_image.h"

#include <LuaBridge/Array.h>
#include <LuaBridge/Vector.h>


// 枚举类绑定

template <>
struct luabridge::Stack<dl::File::CopyMode> : luabridge::Enum<dl::File::CopyMode,
	dl::File::CopyMode::NONE,
	dl::File::CopyMode::OVERRIDE,
	dl::File::CopyMode::SKIP>
{
};

namespace dl
{
	void lua_log(std::string_view str)
	{
		log(str);
	}


	void lua_register_base(lua_State* L)
	{
		luabridge::getGlobalNamespace(L)
			.addFunction("log", lua_log);

		luabridge::getGlobalNamespace(L)
			.beginNamespace("String")
			.addFunction("ErasePath", &String::ErasePath)
			.endNamespace();

		luabridge::getGlobalNamespace(L)
			.beginNamespace("Img")
			.addVariable("REGEX_FORMAT", &Img::REGEX_FORMAT)
			.endNamespace();
		luabridge::getGlobalNamespace(L)
			.addFunction("createImage", &createImage)
				//luabridge::overload<const Size&, const Color&>(&createImage))
			.addFunction("saveImage", &saveImage);
	}

	void lua_register_system(lua_State* L)
	{
		luabridge::getGlobalNamespace(L)
			.beginClass<ParamWindow>("ParamWindow")
			.addConstructor<void (*)()>() // 忽略这个构造会出错……
			.addProperty("title", &ParamWindow::_strTitle)
			.endClass();

		luabridge::getGlobalNamespace(L)
			.beginClass<System>("System")
			.addFunction("SetFuncRun", &System::lua_SetFuncUpdate)
			.addFunction("Start", (void(System::*)(const ParamWindow&))&System::Start)
			.endClass();

		auto result = luabridge::push(L, g_system);
		lua_setglobal(L, "g_system");
	}

	void lua_register_file(lua_State* L)
	{
		using namespace File::Lua;


		luabridge::getGlobalNamespace(L)
			.beginNamespace("g_file")
			.beginNamespace("CopyMode")
			.addVariable("NONE", File::CopyMode::NONE)
			.addVariable("OVERRIDE", File::CopyMode::OVERRIDE)
			.addVariable("SKIP",File::CopyMode::SKIP)
			.endNamespace()
			.endNamespace();

		luabridge::getGlobalNamespace(L)
			.beginNamespace("g_file")
			.addFunction("GetPathFileAll", &lua_GetPathFileAll_3, &lua_GetPathFileAll_2, &lua_GetPathFileAll_1)
			.addFunction("GetAbsolute", &File::GetAbsolute)
			.addFunction("GetRelative", &File::GetRelative)
			.addFunction("CreateFolder", &File::CreateFolder)
			.addFunction("Rename", &File::Rename)
			.addFunction("Copy", &File::Copy)
			.addFunction("GetFilePath", &File::GetFilePath)
			.addFunction("GetFileName", &File::GetFileName)
			.endNamespace();
	}

	void lua_register_gfx(lua_State* L)
	{
		luabridge::getGlobalNamespace(L)
			.beginClass<Graphics>("Graphics")
			.addFunction("Rectangle2D", &Graphics::Rectangle2D)
			.endClass();

		auto result = luabridge::push(L, g_gfx);
		lua_setglobal(L, "g_gfx");
	}

	void lua_register_ui(lua_State* L)
	{
		using namespace UI;
		luabridge::getGlobalNamespace(L)
			.beginClass<Panel>("UIPanel")
			.addFunction("Add", (void(Panel::*)(UI::Text*))&Panel::Add)
			.endClass();

		luabridge::getGlobalNamespace(L)
			.beginClass<UI::Text>("UIText")
			.addFunction("SetString", &UI::Text::SetString)
			.addFunction("SetLang", &UI::Text::SetLang)
			.endClass();

		luabridge::getGlobalNamespace(L)
			.beginClass<Manager>("UIManager")
			.addFunction("CreatePanel", (Panel * (Manager::*)()) & Manager::CreatePanel)
			.addFunction("CreateText", &Manager::CreateText)
			.addFunction("CreateTextDefault", &Manager::CreateTextDefault)
			.endClass();

		auto result = luabridge::push(L, g_ui);
		lua_setglobal(L, "g_ui");
	}

	void lua_register_factory(lua_State* L)
	{
		/*luabridge::getGlobalNamespace(L)
			.beginClass<Factory>("Factory")
			.addFunction("CreateText", &Factory::CreateText)
			.endClass();

		auto result = luabridge::push(L, g_factory);
		lua_setglobal(L, "g_factory");*/
	}

#if DL_PLATFORM == DL_PLATFORM_WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
	void lua_register_win32(lua_State* L)
	{
		luabridge::getGlobalNamespace(L)
			.addFunction("system", &system);
	}

#endif

	void lua_register_all(lua_State* L)
	{
		lua_register_base(L);
		lua_register_system(L);
		lua_register_file(L);
		lua_register_gfx(L);
		lua_register_ui(L);
		lua_register_factory(L);

#if DL_PLATFORM == DL_PLATFORM_WIN32
		lua_register_win32(L);
#endif
	}

}