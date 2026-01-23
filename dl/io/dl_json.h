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
#include "base/dl_array.h"
#include "memory/dl_buffer.h"

using json = nlohmann::json;

//! json格式
namespace dl::Json
{

	extern bool g_bJsonLog;

/**
* @brief 设置是否提示输出日志（请直接使用DisableLog来关闭后，自动恢复）
*/
void SetLog(bool open);

//! 临时关闭json日志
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
		// 存在但失败，必须报错
		log_err("json取值失败（{}）: {}", name, e.what());
	}
	return false;
}
/**
* @brief 从json返回值，不存在则返回false，打印日志
*/
template<typename T>
bool Get(const json& j, T& t)
{
	try
	{
		t = j;
		return true;
	}
	catch (nlohmann::detail::exception& e)
	{
		// 存在但失败，必须报错
		log_err("json取值失败: {}", e.what());
	}
	return false;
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

namespace dl
{
	template<typename T, size_t N>
	void from_json(const json& j, Array<T, N>& arr)
	{
		for (size_t i = 0; i < N; ++i)
		{
			arr[i] = j.at(i).get<T>();
		}
	}

	template<typename T, size_t N>
	void to_json(json& j, const Array<T, N>& arr)
	{
		j = json::array();
		for (size_t i = 0; i < N; ++i)
		{
			j.push_back(arr[i]);
		}
	}
}
