/**
* @file		dl_system.h
* @brief	引擎主系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-23
*
* @note
*/
#pragma once

namespace dl
{
void InitEngine();
void ReleaseEngine();

class SystemImp;
class System
{
public:
	using Func = void (*)(void);
	System();
	~System();
	/**
	* @brief 创建窗口 并进入 游戏循环
	*/
	void Start();
	/**
	* @brief 设置 初始化函数
	*/
	void SetFuncInit(Func func) { _funcInit = func; }
	/**
	* @brief 设置 帧函数
	*/
	void SetFuncRun(Func func) { _funcRun = func; }
private:
	SystemImp* _imp;
	Func _funcInit;
	Func _funcRun;
};
extern System* g_system;
}