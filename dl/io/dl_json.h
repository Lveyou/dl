/**
* @file		dl_json.h
* @brief	json格式相关
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-22
*
* @note		基于 nlohmann::json
*/
#pragma once

#include <json.hpp>

#include "io/dl_log.h"
#include "memory/dl_buffer.h"

using json = nlohmann::json;

namespace dl::Json
{

	extern bool g_bJsonLog;

	enum class Type
	{
		NONE,
		STRING,
		ARRAY,
		OBJECT,
	};
/**
* @brief 设置是否提示输出日志（请直接使用DisableLog来关闭后，自动恢复）
*/
void SetLog(bool open);

struct DisableLog
{
	DisableLog() { SetLog(false); }
	~DisableLog() { SetLog(true); }
};

/**
* @brief 从 文件 构建json对象
* @note 失败返回null，并输出日志
*/
json Parse(std::string_view path_name);

/**
* @brief 从 内存 构建json对象
* @note 失败返回null，并输出日志
*/
json Parse(BufferView buf);

/**
* @brief 从json返回值，不存在则返回false，打印日志
*/
template<typename T>
bool Get(const json& j, const std::string& name, T& t)
{
	auto iter = j.find(name);
	if (iter == j.end())
	{
		if(g_bJsonLog)
			log_err("json取值失败：{}", name);
		return false;
	}
	try
	{
		t = *iter;
		return true;
	}
	catch (nlohmann::detail::exception& e)
	{
		if (g_bJsonLog)
			log_err("json取值失败（{}）: {}", name, e.what());
	}
	return false;
}

inline Type GetType(const json& j, const std::string& name)
{
	// todo
	auto iter = j.find(name);
	if (iter == j.end())
		return Type::NONE;
	if (iter->is_string())
		return Type::STRING;
	else if (iter->is_array())
		return Type::ARRAY;
	return Type::NONE;
}
/**
* @brief dump
*/
inline std::string Dump(json& j)
{
	return j.dump(4);
}
/**
* @brief dump
*/
inline std::string Dump(BufferView buf)
{
	json j = Parse(buf);
	if (j.is_null())
		return {};
	return Dump(j);
}

}

