/**
* @file		dl_infoware.h
* @brief	infoware库包装
*
*
* @version	1.0
* @author	lveyou
* @date		25-09-20
*
* @note		
*/
#pragma once

#include <infoware/infoware.hpp>

namespace dl::Infoware
{
	void DumpCpu();
	void DumpGpu();
	void DumpPci();
	void DumpSytem();
	inline void DumpAll()
	{
		DumpCpu();
		DumpGpu();
		DumpPci();
		DumpSytem();
	}

	void DumpSimple();
}