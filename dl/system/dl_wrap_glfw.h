/**
* @file		dl_wrap_glfw.h
* @brief	glfw类型包装
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-12
* 
* @note		安卓不支持glfw
*/
#pragma once

#if (DL_PLATFORM == DL_PLATFORM_ANDROID)
#include <android/native_window_jni.h>
#endif

namespace dl
{
class GLFWwindow
{
public:
    ANativeWindow* _window;
    GLFWwindow():
        _window{nullptr}
    {}
};

class GLFWmonitor
{

};

inline bool glfwInit() { return true; }

inline bool glfwWindowShouldClose(GLFWwindow* window) { return false; }

inline void glfwGetFramebufferSize(GLFWwindow* window, int* w, int* h)
{
    *w = 800;
    *h = 600;
}

inline const char** glfwGetRequiredInstanceExtensions(uint32_t* count)
{
    static const char* ret[] = {
            "VK_KHR_surface",
            "VK_KHR_android_surface"
    };
    *count = 2;
    return ret;
}

inline void glfwWaitEvents(){}
inline void glfwPollEvents(){}
inline void glfwDestroyWindow(GLFWwindow* window){}
inline void glfwTerminate(){}
inline void glfwSetCursorPos(GLFWwindow* window, int x, int y){}
inline void glfwSetWindowShouldClose(GLFWwindow* window, int){}
inline void glfwSetClipboardString(void*, const char*){}
inline const char* glfwGetClipboardString(void*){}


inline void glfwGetWindowSize(GLFWwindow* window, int* w, int* h){}
inline void glfwGetMonitorWorkarea(GLFWmonitor* monitor, int* x, int* y, int* w, int* h){}
inline void glfwGetWindowSize(GLFWwindow* window, int x, int y){}
inline void glfwSetWindowPos(GLFWwindow* window, int x, int y){}
}