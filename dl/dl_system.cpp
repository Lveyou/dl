#include "dl_system.h"
#include "io/dl_log.h"

namespace dl
{

void initEngine()
{
#if (DL_PLATFORM == DL_PLATFORM_WIN32)
	system("chcp 65001");
#endif
	g_log = new LogSystem;
}

void releaseEngine()
{
	delete g_log;
}

}

