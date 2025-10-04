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
#include <system/dl_system.h>
#include <system/dl_android.h>
#include <io/dl_log.h>

// 输入事件处理
static int32_t engine_handle_input(struct android_app* app)
{
    auto* engine = (struct engine*)app->userData;
    auto ib = android_app_swap_input_buffers(app);
    if (ib && ib->motionEventsCount)
    {
        for (int i = 0; i < ib->motionEventsCount; i++)
        {
            auto* event = &ib->motionEvents[i];
            int32_t ptrIdx = 0;
            switch (event->action & AMOTION_EVENT_ACTION_MASK)
            {
                case AMOTION_EVENT_ACTION_POINTER_DOWN:
                case AMOTION_EVENT_ACTION_POINTER_UP:
                    // Retrieve the index for the starting and the ending of any secondary pointers
                    ptrIdx = (event->action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >>
                                                                                       AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
                case AMOTION_EVENT_ACTION_DOWN:
                case AMOTION_EVENT_ACTION_UP:
                {
                    int x = GameActivityPointerAxes_getAxisValue(
                            &event->pointers[ptrIdx], AMOTION_EVENT_AXIS_X);
                    int y = GameActivityPointerAxes_getAxisValue(
                            &event->pointers[ptrIdx], AMOTION_EVENT_AXIS_Y);
                    dl::log_msg("安卓事件：{},{}", x, y);
                }
                    break;
                case AMOTION_EVENT_ACTION_MOVE:
                    // Process the move action: the new coordinates for all active touch pointers
                    // are inside the event->pointers[]. Compare with our internally saved
                    // coordinates to find out which pointers are actually moved. Note that there is
                    // no index embedded inside event->action for AMOTION_EVENT_ACTION_MOVE (there
                    // might be multiple pointers moved at the same time).
                    //...
                    break;
            }
        }
        android_app_clear_motion_events(ib);
    }

    // Process the KeyEvent in a similar way.
    //...
    return 0;
}

// 主函数
void android_main(android_app* app) 
{
	// other init code.

    // 过滤器
	android_app_set_key_event_filter(app, NULL);
	android_app_set_motion_event_filter(app, NULL);

	// additional init code, and game loop code.
	while (true)
    {
		// Read all pending events.
		int events;
		struct android_poll_source* source;

		// If not animating, block forever waiting for events.
		// If animating, loop until all events are read, then continue
		// to draw the next frame of animation.
		while ((ALooper_pollOnce(0, nullptr, &events,
			(void**)&source)) >= 0)
        {
			// Process this app cycle or inset change event.
			if (source)
                source->process(source->app, source);

			//... // Other processing.

            if (app->destroyRequested)
            {
                //engine_term_display(&engine);
                return;
            }
		}
		// Process input events if there are any.
		engine_handle_input(app);

		if (1)
        {
			// Draw a game frame.
		}
	}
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