/**
* @file		dl_squirrel.h
* @brief	squirrel脚本语言
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-19
*
* @note
*/
#pragma once

#include "memory/dl_buffer.h"

namespace dl
{

class SquirrelImp;
class Squirrel
{
public:
	Squirrel();
	~Squirrel();


	void Compile(BufferView buf);

	void Call();

private:
	SquirrelImp* _imp;
};

extern Squirrel* g_squirrel;

}