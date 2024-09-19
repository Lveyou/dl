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

#include "io/dl_json.h"

namespace dl
{
//! 模组框架
class Mod
{
	friend class ModManager;
public:
	Mod();
private:
	std::string _name;
	std::string _author;
	std::string _versionType;
	std::array<size_t, 3> _versionCode;

	bool _load_config(json& j);
};

class ModManager
{
public:	
	/**
	* @brief 加载模组
	* @param[in] path 路径
	*/
	void LoadMod(std::string_view path);
private:
	std::vector<Mod> _allMod;
};
}
