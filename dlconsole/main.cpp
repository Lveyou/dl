#include <dl.h>
using namespace dl;

int main()
{
	Engine::Init();

	Mat::Test();

	Engine::Release();
	return 0;
}
