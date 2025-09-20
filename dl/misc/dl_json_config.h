/**
* @file		dl_json_config.h
* @brief	json自动化配置
*
*
* @version	1.0
* @author	lveyou
* @date		24-11-21
*
* @note		首先定义json文件，然后生成C++代码，最后通过json文件显示可视化编辑界面
*/
#pragma once

#include "io/dl_log.h"
#include "io/dl_json.h"
#include "misc/dl_value.h"

namespace dl
{
//! 配置代码生成器
class JsonConfig
{
public:
	struct GenerateParam
	{
		std::string _filename;
		std::string _author;
		std::string _logFunction;
		bool _bRegisterLua = false;
	};

	struct Node
	{
		std::string _var;	// 变量名
		std::string _name;	// 显示名
		std::string _desc;	// 描述
		Value _value;		// 值
	};
	JsonConfig()
	{

	}

	/**
	* @brief 加载原始配置
	* @note 
	*/
	bool Load(std::string_view path_name)
	{
		json j = Json::Parse(path_name);
		if (j.is_null())
			return false;

		_root = _parse_node(j, "__root");
		return true;
	}

	/**
	* @brief 生成C++代码
	* @note	定义、用户配置读写代码
	*/
	std::string GenerateCode(const GenerateParam& param);

	/**
	* @brief 生成用户配置
	* @param[in] map_type 类型替换
	* @note
	*/
	std::string GenerateConfigUser(const std::unordered_map<std::string, std::string>& map_type = {});

private:
	Value _root;

	//! json、变量名（Node）	->	Value
	Value _parse_node(json& j, std::string_view var);

	//! json、变量类型		->	Value
	Value _parse_value(json& j, std::string_view type);
};
}