#include <dl_type.h>
#include <dl_range.h>
#include <dl_io.h>
#include <dl_string.h>
#include <dl_system.h>
#include <dl_time.h>
#include <render/dl_sprite.h>
#include <render/dl_factory.h>
#include <dl_engine.h>
#include <io/dl_file.h>
#include <script/dl_squirrel.h>
#include <render/dl_graphics.h>
#include <io/dl_file_xlsx.h>
#include <misc/dl_code_writer.h>

#include "ui_main.h"

using namespace dl;

struct Base
{
	gcSprite spr;
	gcText txt;
	gcSprite spr_logo;
	Sprite9* spr9;
	Base():
		spr9{nullptr}
	{}
	~Base()
	{
		delete spr9;
	}
};
Base* base;

UIMain* g_uiMain;
CodeWriter::Segment* s;

void Init()
{
	g_ui->SetStandardSize({ 800, 600 });
	g_ui->RegisterAll("ui/");

	base = new Base;
	base->spr = g_factory->CreateSpriteDefault();

	base->txt = g_factory->CreateTextDefault();
	base->txt->SetOutline(0);
	base->txt->SetFontSize(24);
	base->txt->SetString("C++ drawing libaray");

	base->spr_logo = g_factory->CreateSprite("vk_logo");
	base->spr_logo->SetOrder(0.5f);

	base->spr9 = Sprite9::Create("bg0");
	
	// xlsx
	Vector2<std::string> vec2;
	FileXlsx::Read("test.xlsx", vec2);

	/*std::vector<std::string> vec_str = String::FormatString2(vec2);
	std::string str;
	for (auto& iter : vec_str)
	{
		str += iter;
		str += '\n';
	}*/

	//s = CodeWriter::Create(vec2);
	//s->Output("out_code.h");

	//base->txt->SetString(str);

	g_uiMain = new UIMain;

	Buffer buf = File::GetBuffer("script/test.nut");
	//g_squirrel->Compile(buf);

	g_squirrel->Call();
}

void Run()
{
	g_ui->SetHide(g_input->KeyState(KeyCode::F2));

	g_uiMain->Run();

	if (g_input->KeyState(KeyCode::F1))
	{
		g_ui->RenderDebug();
	}

	//base->txt->Render();
	/*base->spr->Render();
	base->txt->Render();
	base->spr_logo->Render();*/

	//g_gfx->Dot({ 400, 300, 0.5f });
	//g_gfx->Line({ 20, 20, 0 }, { 800, 600, 0 });
	//g_gfx->Triangle({ 400, 10, 0 }, { 10, 500, 0 }, { 750, 550, 0 });
	//g_gfx->TriangleSolid({ 0, 0, 0 }, { 100, 0, 0 }, { 10, 250, 0 });

	//g_gfx->Love();

	//base->spr9->Render();
}

void Release()
{
	delete s;
	delete g_uiMain;
	delete base;
}

int main()
{
	Engine::Init();

	log("hello dl!");
	log("中文");
	constexpr Point a{100, 100};
	constexpr Point b{200, 200};

	constexpr Point c = a + b;

	constexpr Point d = Every::Clamp(c, 120, 150);

	//log(to_string(d));

	//
//	File::CreateFolder(File::PathStorage() + "image/");
//	Image* img = createImageSvg("vulkan-logo.svg", { 800, 600 });
//	saveImage(img, File::PathStorage() + "image/vk_logo.png");
//	delete img;

	//Image* img1 = createImageWebp("man.webp");
	//saveImage(img1, "image/man.png");
	//delete img1;

	g_time->SetFPS(60);
	g_system->SetFuncInit(Init);
	g_system->SetFuncRun(Run);
	ParamWindow p;
	p._size = { 1920, 1080 };
	g_system->Start(p);

	Release();
	Engine::Release();
	return 0;
}

#if DL_PLATFORM == DL_PLATFORM_ANDROID
#include <jni.h>
extern "C"
JNIEXPORT void JNICALL
Java_com_lveyou_dltest_MainActivity_dl_1android_1main(JNIEnv *env, jobject thiz)
{ main(); }
#endif

