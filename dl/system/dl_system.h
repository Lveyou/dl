/**
* @file		dl_system.h
* @brief	窗口主系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-23
*
* @note
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include <string_view>
#include <vector>

#include "dl_type.h"
#include "base/dl_type_user.h"

namespace dl
{
//! 全屏模式
enum class FullScreenMode
{
	WINDOW,
	FULL,
	FULL_WINDOW
};
//! 屏幕方向
enum class WindowDirection
{
	UP,
	RIGHT,
	DOWN,
	LEFT
};

//! 创建窗口参数
struct ParamWindow
{
	std::string _strTitle;
	Size _size;
	FullScreenMode _fullScreenMode; //0.窗口 1.全屏 2.全屏窗口
	bool _bHideTitle;

	ParamWindow() :
		_strTitle{ "C++ drawing library" },
		_size{ 800,600 },
		_fullScreenMode{ FullScreenMode::WINDOW },
		_bHideTitle{ false }
	{}
};

//! 运行步骤
enum class SystemStep
{
	START,
	UPDATE,
	RENDER,
	RELEASE,
};

class SystemImp;
//! 系统
class System
{
public:
	using Func = void (*)(void);
	System();
	~System();

	/**
	* @brief 进入 游戏循环
	* @param[in] json_window 窗口配置
	* @param[in] json_path 资源路径配置
	*/
	void Start(std::string_view json_window,
		std::string_view json_path = "");

	/**
	* @brief 创建窗口 并进入 游戏循环
	*/
	void Start(const ParamWindow& param = {});
	/**
	* @brief 创建窗口 并进入 游戏循环
	*/
	void Exit();
	/**
	* @brief 设置 初始化函数
	*/
	void SetFuncInit(Func func) { _funcInit = func; }
	/**
	* @brief 设置 帧函数
	*/
	void SetFuncRun(Func func) { _funcRun = func; }

	/**
	* @brief 设置鼠标位置，不用此来实现摄像机
	* @param[in] xy 位置
	* @note 使用g_input获得鼠标位置
	*/
	void SetCursorPosition(Point xy);

	/**
	* @brief 返回窗口大小
	*/
	Size GetWindowSize();
	/**
	* @brief 获取桌面大小，不包含任务栏
	*/
	Size GetWorkArea();
	/**
	* @brief 设置窗口位置
	*/
	void SetWindowPoint(const Point& xy);

	/**
	* @brief 设置窗口居中（以工作区大小）
	*/
	void SetWindowCenter();
	/**
	* @brief 设置窗口标题
	*/
	void SetWindowTitle(std::string_view str);
	/**
	* @brief 窗口是否存在
	*/
	bool IsWindowExist();

	//! 返回上一帧绘图信息
	const RenderInfo2D& GetRenderInfo2D();
	const RenderInfo3D& GetRenderInfo3D();

	/**
	* @brief 截屏
	*/
	void ScreenShot(std::string_view path_name);

	enum class CursorMode
	{
		NORMAL,
		HIDE,
		DISABLE
	};
	/**
	* @brief 设置光标模式
	* @note 调用后，会触发光标移动事件，会强制鼠标两帧间隔归0s
	*/
	void SetCursorMode(CursorMode mode);

	/**
	* @brief 设置剪贴板
	*/
	void SetClipboardString(std::string_view str);
	/**
	* @brief 返回剪贴板
	*/
	std::string GetClipboardString();

	/**
	* @brief 清空拖入文件列表
	*/
	void ClearDropFile()
	{
		_vecDropFile.clear();
	}
	/**
	* @brief 返回拖入文件列表
	*/
	const std::vector<std::string>& GetDropFile()
	{
		return _vecDropFile;
	}
	/**
	* @brief 系统框提示
	* @param[in] title 标题
	* @param[in] text 内容
	*/
	void ShowMessageBox(std::string_view title, std::string_view text);

	//! 设置全屏
	void SetFullScreen(FullScreenMode mode, const Size& size = {});

	//! 设置窗口大小
	void SetWindowSize(const Size& size);

	void SetWindowDirection(WindowDirection dir)
	{
		_dir = dir;
	}

    //! 返回屏幕方向
	WindowDirection GetWindowDirection() { return _dir; }

	//! 返回引擎运行状态
	SystemStep GetStep() { return _step; }

	//! 硬件码（md5 长度32）
	std::string GetHardwareId();

	//! 返回用户名
	std::string GetUserName();

	//! 内部调用
	void _add_drop_file(std::string_view str)
	{
		_vecDropFile.push_back(std::string{ str });
	}

	SystemImp* GetImp() { return _imp; }

	// 提前初始化，以便使用glfw的一些接口，例如显示器相关
	void _init_glfw();
	void _delete_glfw();

	// 触发窗口大小变更（用户请勿调用）
	void _resize();
    // 设置屏幕方向（用户请勿调用）
	void _set_dir(WindowDirection dir) { _dir = dir; }
	// 屏幕方向处理glfw输入坐标
	void _convert_glfw_to_system(Point& xy);
	void _convert_system_to_glfw(Point& xy);
	//--------------------------lua----------------------------
	void lua_SetFuncUpdate(std::string_view str);
private:
	SystemImp* _imp;
	Func _funcInit;
	Func _funcRun; 
	SystemStep _step;

	CursorMode _cursorMode;
	bool _bCursorModeChange;

	void* _nativeWindow;

	std::vector<std::string> _vecDropFile;
	FullScreenMode _fullScreenMode;
	Size _desktopSize;// 仅用于恢复全屏到窗口全屏使用
	WindowDirection _dir;

	struct
	{
		std::string _funcUpdate;
	}_lua;

	bool _start_init(const ParamWindow& param);
	void _start_loop();
};
extern System* g_system;
}

#endif