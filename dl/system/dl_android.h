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

#if DL_PLATFORM == DL_PLATFORM_ANDROID

//#include <android/native_window_jni.h>
namespace dl
{

struct AndroidData
{
    JNIEnv* _env;
    jobject _surface;
    AndroidData():
    _env{nullptr},
    _surface{nullptr}
    {}
};
extern AndroidData* g_android;

}
#endif