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
#include "base/dl_list_mt.h"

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
		//! 返回所有输出
		std::string GetOutput()
		{
			std::lock_guard guard{ _mutexRet };
			return _result._str;
		}
		//! 按行返回（不包含换行符）
		ListMultiThread<std::string>& GetOutputLine()
		{
			return _listLine;
		}
		Instance() :
			_thread{ nullptr },
			_p{ nullptr },
			_bEnd{ false }
		{
		}
		~Instance();
	private:
		Thread* _thread;
		subprocess::Popen* _p;
		std::vector<std::string> _cmd;
		bool _bEnd;
		std::mutex _mutexRet;
		Result _result;
		ListMultiThread<std::string> _listLine;
	};

	// 阻塞调用
	static bool Exec(const std::vector<std::string>& cmd, Result& result);

	// 异步调用
	static bool ExecMulti(const std::vector<std::string>& cmd, Instance& instance);



	static void Send(Instance& instance, std::string_view str);
private:
	static void _thread_exec(void* p);


	static std::string _read(Instance& instance);
};
}