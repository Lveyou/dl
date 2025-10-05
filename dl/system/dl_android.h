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
#include <android/native_window_jni.h>
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <android/asset_manager_jni.h>
#include <android/asset_manager.h>

#include "io/dl_log.h"
#include "base/dl_type_def.h"

namespace dl
{

// 安卓输入事件处理
int32_t Android_HandleInput(android_app* app);

// 安卓事件处理
bool Android_ProcessEvent(android_app* app);

// 安卓app_cmd处理
void Android_OnAppCmd(android_app *app, int32_t cmd);

    //! 安卓平台特有句柄
struct AndroidData
{
    android_app* _app;
    bool _bSurfaceReady;
    Point _sizeWindow;
    AndroidData(android_app* app):
        _app{app},
        _bSurfaceReady{false},
        _sizeWindow{}
    {}
    void Init()
    {
        // 过滤器
        android_app_set_key_event_filter(_app, NULL);
        android_app_set_motion_event_filter(_app, NULL);

        _app->onAppCmd                                  = Android_OnAppCmd;
        //app->activity->callbacks->onContentRectChanged = on_content_rect_changed;
        _app->userData                                  = this;

		do
		{
			if (!Android_ProcessEvent(_app))
			{
                log_info0("Android app has been destroyed by the OS!");
				return ;//ExitCode::Close;
			}
		} while (!_bSurfaceReady);
    }
};
extern AndroidData* g_android;

// glfw接口安卓平台封装
struct GLFWwindow{};
struct GLFWmonitor{};

inline bool glfwInit() { return true; }

inline bool glfwWindowShouldClose(void *window) {
    return g_android->_app->destroyRequested;
}

inline void glfwGetFramebufferSize(void *window, int *w, int *h) {
    *w = 800;
    *h = 600;
}

inline const char **glfwGetRequiredInstanceExtensions(uint32_t *count) {
    static const char *ret[] = {
            "VK_KHR_surface",
            "VK_KHR_android_surface"
    };
    *count = 2;
    return ret;
}

inline void glfwWaitEvents() {}

inline void glfwDestroyWindow(void *window) {}

inline void glfwTerminate() {}

inline void glfwSetCursorPos(void *window, int x, int y) {}

inline void glfwSetWindowShouldClose(void *window, int)
{

}

inline void glfwSetClipboardString(void *, const char *) {}

inline const char* glfwGetClipboardString(void *)
{
    return "not supprot!";
}


inline void glfwGetWindowSize(void *window, int *w, int *h)
{
    *w = g_android->_sizeWindow[0];
    *h = g_android->_sizeWindow[1];
}

inline void glfwGetMonitorWorkarea(void *monitor, int *x, int *y, int *w, int *h) {}

inline void glfwGetWindowSize(void *window, int x, int y) {}

inline void glfwSetWindowPos(void *window, int x, int y) {}

inline void glfwPollEvents()
{
    Android_ProcessEvent(g_android->_app);
}

}
#endif