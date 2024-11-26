#include <dl.h>
using namespace dl;

//Client client;
//void client_send(void*)
//{
//	while (true)
//	{
//		//client.Send("客户端发送数据");
//		std::this_thread::sleep_for(std::chrono::seconds(2));
//	}
//}

int main()
{
	//String::TestSplit();
	Engine::Init();

	//Mat::Test();
	/*Thread* t = g_thread->Create();
	t->Start(client_send, nullptr);*/

	//{
	//	Server server;
	//	if (!server.Accept())
	//	{
	//		log_err("服务器Accept失败！");
	//		return -1;
	//	}
	//	server.Run();

	//	Client client;
	//	if (!client.Connent())
	//	{
	//		log_err("客户端Connect失败！");
	//		return -1;
	//	}

	//	size_t i = 0;
	//	while (i++ < 10)
	//	{
	//		log_info("客户端发送！");
	//		client.Send(CreateBufferView("Hello dl!"));
	//		std::this_thread::sleep_for(std::chrono::seconds(1));
	//	}
	//}

	//TestScript(SCRIPT_TEST_SCOPE);


	//Buffer buf = File::GetBuffer("E:/logo.png");

	//std::string str;
	//str += "constexpr std::vector<unsigned char> g_logoImage = {\n";
	//size_t i = 0;
	//for (auto& ch : buf)
	//{
	//	str += fmt::format("0x{:02x}, ", ch);
	//	++i;
	//	if (i % 10 == 0)
	//		str += "\n";
	//}
	//str += "};\n";
	//File::SaveString(str, "E:/logo.h");

	std::string_view str_u8 = R"(老师的咖啡机收到了咖啡机
		收到冯老师肯德基菲拉斯

		第三方计算逻辑<><><> < |||\\\; ':"":";????///.,.!@#$%^&*()
		~
		`12234567890- = []\{}';\,*/-+
		鲁大师快捷方式~@@##￥ % …… % …… & *（））—— + “ | ”：L ? > < M《》
		？？。、。、、《《、、、||||
		胜多负少
		水电费垃圾分类第三方

		阿斯蒂芬索拉卡到付件啊
		水电费水电费
		适得府君书)";
	std::string str = CodeCvt::Utf8ToMultiByte(str_u8);
	log_msg0(CodeCvt::MultiByteToUtf8(str));
	std::string_view str_sub = CodeCvt::ANSIExtend::GbkSub(str, 265);

	log_msg0(CodeCvt::MultiByteToUtf8(str_sub));
	JsonConfig config;
	if (config.Load("json_config.json"))
		config.GenerateCode();

	Engine::Release();
	return 0;
}
