extern int Main();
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
