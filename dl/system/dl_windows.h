/**
* @file		dl_windows.h
* @brief	win32相关接口
*
* @version	1.0
* @author	lveyou
* @date		24-04-12
*
* @note		必须使用 DL_PLATFORM ==  DL_PLATFORM_WIN32
			来判断，避免未包含头文件引起误判
*/
#pragma once

#if DL_PLATFORM == DL_PLATFORM_WIN32
#include <string>
#include <string_view>

#include "system/dl_platform.h"
#include "dl_type.h"

//! Windows平台接口
namespace dl::Win32
{
	//! 多开限制，返回真表示可以启动
	class SystemMutex
	{
	public:
		SystemMutex(std::string_view name, size_t count);
		~SystemMutex();
		operator bool() { return _free; }
	private:
		void* _mutex; // HANDLE
		bool _free;
	};

	//! 打开网页、文件夹、文件、程序
	//! 调用ShellExecuteA函数，绝对路径和相对路径对于不同被调用程序，效果不一样，所以这里不做专门，而是调用者按需转换
	
	/**
	* @brief 打开网页、文件夹、文件、程序
	* @param[in] url 路径
	* @param[in] cmd 命令行参数
	* @param[in] work_path 工作目录
	* 
	* @note 本质调用ShellExecuteA函数。
	*	绝对路径和相对路径对于不同被调用程序，效果不一样，所以内部不做处理，而是调用者按需转换
	*/
	bool OpenUrl(std::string_view url,
		std::string_view cmd = {},
		std::string_view work_path = {});
	// 常用路径检测文件是否存在
	enum WindowsSearchType
	{
		EWST_PROGRAM = 1 << 0,	// Program Files
		EWST_PROGRAM_X86 = 1 << 1,	// Program Files (x86)
		EWST_APPDATA_LOCAL = 1 << 2,	// AppData/Local
		EWST_PROGRAM_DATA = 1 << 3,	// ProgramData
		EWST_ALL = 0xffffffff
	};
	//! 常见路径搜索
	std::string SearchPathX(std::string_view path_child, int type);
	//! 返回工作区大小（请优先使用glfw）
	Size GetWorkArea();
	//! 返回桌面大小（请优先使用glfw）
	Size GetDesktopSize();
}

#ifdef __AFX_H__
//! MFC相关
namespace dl
{
	inline std::string to_string(const CStringA& str)
	{
		return { str.GetString(), str.GetString() + (size_t)str.GetLength() };
	}
	inline std::string to_string(const CStringW& str)
	{
		return CodeCvt::WideCharToUtf8(str.GetString());
	}
	inline CStringW to_CStringW(std::string_view str)
	{
		return CodeCvt::Utf8ToWideChar(str).c_str();
	}
	template<typename T>
	std::string GetUIText(T& wnd)
	{
		CStringW str;
		wnd.GetWindowTextW(str);
		return CodeCvt::WideCharToUtf8(str.GetBuffer());
	}
	template<typename T>
	void SetUIText(T& wnd, std::string_view str)
	{
		wnd.SetWindowTextW(CodeCvt::Utf8ToWideChar(str).c_str());
	}
	inline bool GetUICheck(CButton& btn)
	{
		return btn.GetCheck() == BST_CHECKED;
	}
	inline void SetUICheck(CButton& btn, bool select)
	{
		btn.SetCheck(select ? BST_CHECKED : BST_UNCHECKED);
	}
}
#endif

#endif