#include "dl_type.h"
#include "dl_range.h"
#include "dl_io.h"
#include "dl_string.h"
#include "dl_system.h"
#include "dl_time.h"
#include "render/dl_sprite.h"

using namespace dl;


gcSprite spr;

void Run()
{
	//spr = g_factory
	//log(std::to_string(g_time->GetFPS()));

	//spr->Render();
}

int main()
{
	InitEngine();

	log("hello dl!");
	log("中文");
	constexpr Point a{100, 100};
	constexpr Point b{200, 200};

	constexpr Point c = a + b;

	constexpr Point d = Every::Clamp(c, 120, 150);

	log(to_string(d));

	g_time->SetFPS(60);
	g_system->SetFuncRun(Run);
	g_system->Start();

	ReleaseEngine();
	return 0;
}