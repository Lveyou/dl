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

namespace dl
{
	class AngelScript;

	void as_register_base(AngelScript* as);
	void as_register_ui(AngelScript* as);

}