/**
* @file		dl_lve.h
* @brief	lve脚本语言
*
*
* @version	1.0
* @author	lveyou
* @date		23-11-27
*
* @note
*/
#pragma once

#include <string>

namespace dl
{
class Lve
{
public:
	class Variable
	{
		enum class Type
		{
			NIL,
			NUMBER,
			STRING,
			FUNCTION,
			TABLE
		};
	};

	void Call(std::string_view str);

	void Test();
private:
	
};

extern Lve* g_lve;

}