/**
* @file		dl_platform.h
* @brief	平台宏
*
* @version	1.0
* @author	lveyou
* @date		23-06-23
*
* @note
*/
#pragma once

#ifdef _WIN32
#define DL_PLATFORM_WIN32
#endif

#ifdef __linux__
#define DL_PLATFORM_LINUX
#endif