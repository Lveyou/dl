/**
* @file		dl_process.h
* @brief	进程封装
*
* @version	1.0
* @author	lveyou
* @date		24-04-12
*
* @note		基于cpp-subprocess库
*/
#pragma once

#include <string>

#include "system/dl_thread.h"

namespace subprocess
{
	class Popen;
}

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
		std::string _str;
	};	
	// 异步调用
	class Instance
	{
		friend class Process;
	public:
		std::string GetOutput()
		{
			std::lock_guard guard{ _mutexRet };
			return _result._str;
		}
	private:
		Thread* _thread;
		subprocess::Popen* _p;
		std::vector<std::string> _cmd;
		bool _bEnd = false;
		std::mutex _mutexRet;
		Result _result;
	};

	// 阻塞调用
	static bool Exec(const std::vector<std::string>& cmd, Result& result);

	// 异步调用
	static bool ExecMulti(const std::vector<std::string>& cmd, Instance& instance);


	// 中止进程
	static void Terminate(Instance& instance);

	static void Send(Instance& instance, std::string_view str);
private:
	static void _thread_exec(void* p);


	static std::string _read(Instance& instance);
};
}