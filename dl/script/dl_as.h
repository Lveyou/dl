/**
* @file		dl_as.h
* @brief	angelscript封装
*
*
* @version	1.0
* @author	lveyou
* @date		24-09-06
*
* @note		
*/
#pragma once

#include <string>

#include <angelscript.h>

namespace dl
{
class AngelScript
{
public:
	struct ModuleInfo
	{
		std::string _pathAbsolute;
	};

	AngelScript();
	/**
	* @brief 初始化设置加载根路径、模块名前缀
	* @param[in] path_root 加载根路径
	* @param[in] file_ext 文件后缀
	* @param[in] name_prefix 模块名前缀
	* @note 例如 res/script/、as、game
	*	在 res/script/ui/main.as的脚本，模块名为game:main
	*/
	void Init(std::string_view path, std::string_view file_ext, std::string_view name_prefix);

	/**
	* @brief 加载模块
	* @param[in] name 模块名
	*/
	void LoadModule(std::string_view name);
	/**
	* @brief 卸载模块
	* @param[in] name 模块名
	*/
	void UnloadModule(std::string_view name);
	/**
	* @brief 执行模块
	* @param[in] name 模块名
	*/
	void ExcuteModule(std::string_view name);

	~AngelScript();
private:
	asIScriptEngine* _engine;
	std::string _pathRoot; // 根路径（可修改）
	std::string _fileExt; // 脚本文件后缀（可修改）
	std::unordered_map<std::string, ModuleInfo> _allModule;
};

extern AngelScript* g_as;
}