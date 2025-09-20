/**
* @file		dl_memory.h
* @brief	内存操作相关
*

* @version	1.0
* @author	lveyou
* @date		22-05-16
*/
#pragma once

#include <cstring>

#include "memory/dl_buffer.h"

// 与freetype编译冲突，不使用zlib（最新zlib貌似已经修复了，所以还是使用）
//#define DL_DISABLE_ZLIB

//! 内存相关
namespace dl::Memory
{
	enum CompressMode
	{
		E_NONE,
		E_ZIP,
		E_LZ4
	};
//-------------------------------------lz4-----------------------------------
/**
* @brief 压缩数据，使用lz4算法
* @param[in] src 原始数据
* @retval 返回0为失败
*/
Buffer CompressLz4(BufferView src);

/**
* @brief 解压缩数据，使用lz4算法
* @param[in] src 解压数据
* @param[in] size_origin 原始大小，填0自动处理，但会降低效率
* @retval 返回0为失败
*/
Buffer DecompressLz4(BufferView src, size_t size_origin = 0);


#ifndef DL_DISABLE_ZLIB
/**
* @brief 压缩数据，使用libz
* @param[in] src 原始数据
* @retval 返回0为失败
*/
Buffer CompressZip(BufferView src);

/**
* @brief 解压缩数据，使用libz
* @param[in] src 解压数据
* @param[in] size_origin 原始大小，填0自动处理，但会降低效率
* @retval 返回0为失败
*/
Buffer DecompressZip(BufferView src, size_t size_origin = 0);
#endif

void TestLz4();

#ifndef DL_DISABLE_ZLIB
void TestZip();
#endif

/**
* @brief memcpy_s的替代品
*/
inline void Copy(void* target, size_t size, const void* source, size_t size_source)
{
	if (size < size_source)
		memcpy(target, source, size);
	else
		memcpy(target, source, size_source);
}


}