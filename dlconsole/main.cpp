#include <dl.h>
using namespace dl;

int main()
{
	String::TestSplit();

	Engine::Init();

	Mat::Test();

	Engine::Release();
	return 0;
}
