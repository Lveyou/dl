/**
* @file		dl_process.h
* @brief	进程封装
*
* @version	1.0
* @author	lveyou
* @date		24-04-12
*
* @note		只支持windows平台
*/
#pragma once

#if DL_PLATFORM == DL_PLATFORM_WIN32
#include <string>

#include "system/dl_thread.h"

namespace dl
{
//! 系统进程（平台相关）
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
	struct ExecMultiData
	{
		Thread* _thread;
		void* _handle;
		std::string _exe;
		std::string _cmd;
		Result _result;
	};

	// 阻塞调用
	static bool Exec(std::string_view exe, std::string_view cmd,
		Result* result = nullptr, ExecMultiData* data = nullptr);

	// 异步调用
	static void ExecMulti(ExecMultiData* data, bool terminate_last = false)
	{
		if (terminate_last)
		{
			data->_thread->Terminate();
			data->_thread->Clear();
		}
		data->_thread->Start(_thread_exec, data);
	}

	// 中止进程
	static void Terminate(ExecMultiData* data);

private:
	static void _thread_exec(void* p)
	{
		ExecMultiData* data = (ExecMultiData*)p;
		Exec(
			data->_exe,
			data->_cmd,
			&data->_result,
			data);
	}
};
}
#endif

