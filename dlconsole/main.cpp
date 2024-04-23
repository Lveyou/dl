#include <dl.h>
using namespace dl;

int main()
{
	//String::TestSplit();

	Engine::Init();

	//Mat::Test();


	Server server;
	if (!server.Accept())
	{
		log_err("·şÎñÆ÷acceptÊ§°Ü£¡");
		return -1;
	}
	server.Run();

	Engine::Release();
	return 0;
}
