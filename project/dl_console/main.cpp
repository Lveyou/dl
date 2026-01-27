#include <dl.h>
using namespace dl;


int main(int argc, char* argv[])
{
	Engine::Init();

	while (true)
	{
		log_msg("{:x}", UidGenerator::CreateUid());
	}
	log_info("程序名: {}", CodeCvt::MultiByteToUtf8(argv[0]));
	

	log_info("程序名: {}", argv[0]);
	log_info("参数总数: {}", argc - 1);
	for (int i = 1; i < argc; i++) {
		log_info("参数{}: {}", i, CodeCvt::MultiByteToUtf8(argv[i]));
	}

	std::string lua_file;
#ifndef NDEBUG
	//lua_file = "批量小写文件名.lua";
	lua_file = "批量缩放图片.lua";
#else
	lua_file = CodeCvt::MultiByteToUtf8(argv[1]);
#endif
	if (!lua_file.empty())
	{
		g_lua->DoFile(lua_file);
	}
	

	Engine::Release();
	return 0;
}
