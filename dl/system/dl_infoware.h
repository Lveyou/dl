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

#include "dl_platform.h"
#if (DL_PLATFORM != DL_PLATFORM_ANDROID && DL_PLATFORM != DL_PLATFORM_APPLE) 
#include <infoware/infoware.hpp>
#endif

namespace dl::Infoware
{
	void DumpCpu();
	void DumpGpu();
	void DumpPci();
	void DumpSystem();
	inline void DumpAll()
	{
		DumpCpu();
		DumpGpu();
		DumpPci();
        DumpSystem();
	}

	void DumpSimple();

	//! 返回cpu特征码
	std::string GetCpuId();
}