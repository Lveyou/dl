/**
* @file		dl_mod.h
* @brief	模组框架
*
*
* @version	1.0
* @author	lveyou
* @date		24-09-19
* 
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "io/dl_json.h"

namespace dl
{
//! 模组
class Mod
{
	friend class ModManager;
public:
	enum class State
	{
		ERR,		// 错误
		DISABLE,	// 未启用
		NORMAL,		// 正常
	};
	Mod();
private:
	//-------------------------config-------------------------
	uint64_t _uid;
	std::string _name;
	std::string _author;
	std::string _versionType;
	std::array<size_t, 3> _versionCode;

	size_t _id;
	State _state;
	std::string _pathRoot;// 根目录

	bool _load_config(json& j);
};
//! 模组管理器
class ModManager
{
public:	
	/**
	* @brief 加载模组
	* @param[in] path 路径
	* @note 无效会创建空Mod
	*/
	void LoadMod(std::string_view path);

	void LoadModAll(std::string_view path);
private:
	std::vector<Mod> _allMod;
};

extern ModManager* g_mod;
}
#endif