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

#include <string>
#if ((DL_CPU_ARCH == DL_CPU_ARCH_AMD64 || DL_CPU_ARCH == DL_CPU_ARCH_X86) && DL_PLATFORM != DL_PLATFORM_ANDROID)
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