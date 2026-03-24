/**
* @file		dl_process.h
* @brief	进程封装
*
* @version	1.0
* @author	lveyou
* @date		24-04-12
*
* @note		基于subprocess.h库
*/
#pragma once

#include <string>

#include "system/dl_thread.h"

namespace dl
{
//! 系统进程
class Process
{
public:
	enum class State
	{
		NONE,	// 空
		START,	// 开始准备
		RUN,	// 正在执行
		END		// 执行完成
	};
	// 调用结果
	struct Result
	{
		int _exitCode;
		std::string _log;
	};	
	// 异步调用
	struct Instance
	{
		Thread* _thread;
		void* _p;
		std::vector<std::string> _cmd;
		Result _result;
		bool _bEnd = false;
		std::mutex _mutexRet;
	};

	// 阻塞调用
	static bool Exec(const std::vector<std::string>& cmd, Result* result = nullptr);

	// 异步调用
	static bool ExecMulti(const std::vector<std::string>& cmd, Instance* instance);


	// 中止进程
	static void Terminate(Instance* data);

	static void Write(Instance* instance, std::string_view str);
private:
	static void _thread_exec(void* p)
	{
		Instance* instance = (Instance*)p;

		while (true)
		{
			instance->_mutexRet.lock();
			instance->_result._log += Process::Read(instance);
			instance->_mutexRet.unlock();
		}
	}


	static std::string Read(Instance* instance);
};
}