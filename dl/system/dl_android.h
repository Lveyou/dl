/**
* @file		dl_android.h
* @brief	安卓相关
*
*
* @version	1.0
* @author	lveyou
* @date		24-01-28
*
* @note
*/
#pragma once

#include "system/dl_platform.h"
#if DL_PLATFORM == DL_PLATFORM_ANDROID

//#include <android/native_window_jni.h>
#include <android/asset_manager_jni.h>
#include <android/asset_manager.h>
namespace dl
{
//! 安卓平台特有句柄
struct AndroidData
{
    JNIEnv* _env;
    jobject _surface;
    AAssetManager* _assetManager;
    bool _bEnd;
    AndroidData():
    _env{nullptr},
    _surface{nullptr},
    _assetManager{nullptr},
        _bEnd{false}
    {}
};
extern AndroidData* g_android;

}
#endif