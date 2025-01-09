#include "ui_main.as"

void main()
{
	// 编译脚本
	g_script.Compile("ui_config.as");
	// 运行模块
	g_script.RunModelou();
	// 加载场景
	g_scene.AddScene()
}