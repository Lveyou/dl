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
	System();
	~System();
	/**
	* @brief 创建窗口 并进入 游戏循环
	*/
	void Start();
private:
	SystemImp* _imp;
};
extern System* g_system;
}