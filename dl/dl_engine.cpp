#include "dl_engine.h"

#if (DL_PLATFORM == DL_PLATFORM_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif
#include "render\dl_free_type.h"
#include "render\dl_factory.h"
#include "render\dl_physics.h"
#include "dl_time.h"
#include "io\dl_input.h"
#include "dl_system.h"


namespace dl
{

FreeType* g_freetype;

void Engine::Init()
{
#if (DL_PLATFORM == DL_PLATFORM_WIN32)
	system("chcp 65001");
#endif
	g_log = new LogSystem;
	//g_modelLoader = new ModelLoader;
	g_freetype = new FreeType;

	//g_audio = new Audio;

	g_time = new Time;
	g_system = new System;
	g_input = new Input;
	g_factory = new Factory;
	//g_ui = new UI::Manager;
	//g_lang = new Language;
	g_physics = new Physics;
}

void Engine::Release()
{
	delete g_physics;
	//delete g_lang;
	//delete g_ui;
	delete g_factory;//先于delete g_vk
	delete g_input;
	delete g_time;
	//delete g_audio;
	//delete g_modelLoader;
	delete g_freetype;
	delete g_system;
	delete g_log;
}

}