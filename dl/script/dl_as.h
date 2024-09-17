/**
* @file		dl_as.h
* @brief	angelscript封装
*
*
* @version	1.0
* @author	lveyou
* @date		24-09-06
*
* @note		
*/
#pragma once

#include <string>

#include <angelscript.h>

namespace dl
{
	class AngelScript
	{
	public:
		AngelScript();

		void LoadFile(std::string_view path_name, std::string_view name_module);

		void Excute(std::string_view name_module);

		~AngelScript();
	private:
		asIScriptEngine* _engine;
	};
}