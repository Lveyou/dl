/**
* @file		dl_as_register.h
* @brief	as脚本接口注册
*
*
* @version	1.0
* @author	lveyou
* @date		24-09-30
*
* @note		
*/
#pragma once

#include <angelscript.h>

namespace dl
{
	void as_register_base(asIScriptEngine* eng);
	void as_register_ui(asIScriptEngine* eng);

}