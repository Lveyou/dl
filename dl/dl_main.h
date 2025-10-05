/**
* @file		dl_main.h
* @brief	平台入口函数统一
*
*
* @version	1.0
* @author	lveyou
* @date		25-01-11
*
*/
extern int Main();

#include "system/dl_platform.h"
#if DL_PLATFORM != DL_PLATFORM_ANDROID

#if DL_DISABLE_CONSOLE
#include <wtypes.h>
int CALLBACK WinMain(
	__in  HINSTANCE hInstance,
	__in  HINSTANCE hPrevInstance,
	__in  LPSTR lpCmdLine,
	__in  int nCmdShow
)
{
	return Main();
}
#else
int main()
{
	return Main();
}
#endif

#else
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <system/dl_android.h>
// 主函数
void android_main(android_app* app)
{
    dl::g_android = new dl::AndroidData(app);
    dl::g_android->Init();
    Main();
    delete dl::g_android;
}

#endif

//#if DL_PLATFORM == DL_PLATFORM_ANDROID
//#include <jni.h>
//#include <system/dl_android.h>
//extern "C"
//JNIEXPORT void JNICALL
//Java_com_lveyou_dl_test_MainActivity_dl_1android_1main(JNIEnv *env, jobject activity, jobject surface, jobject asset_manager)
//{
//	g_android = new dl::AndroidData;
//	g_android->_env = env;
//	g_android->_surface = surface;
//	g_android->_assetManager = AAssetManager_fromJava(env, asset_manager);
//	main();
//	delete g_android;
//}
//#endif