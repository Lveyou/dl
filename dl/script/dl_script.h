/**
* @file		dl_script.h
* @brief	dl脚本语言
*
*
* @version	1.0
* @author	lveyou
* @date		23-11-27
*
* @note
*/
#pragma once

#include <string>
#include <unordered_map>
#include <functional>
#include <cassert>

#include "io/dl_log.h"
#include "script/dl_script_variable.h"
#include "script/dl_script_segment.h"

struct string_hash
{
	using hash_type = std::hash<std::string_view>;
	using is_transparent = void;

	std::size_t operator()(const char* str) const { return hash_type{}(str); }
	std::size_t operator()(std::string_view str) const { return hash_type{}(str); }
	std::size_t operator()(std::string const& str) const { return hash_type{}(str); }
};

namespace dl::Script
{
	void log_script(std::string_view str);


class Manager
{
public:
	class FunctionInfo
	{
	public:
		std::string _name;
		void* _func;
		Variable::Type _ret;
		std::vector<Variable::Type> _param;
	};

	Manager();

	void Call(std::string_view str);

	void Test();

	void RegisterFuntion(std::string_view name, Function func)
	{
		Variable var{ func };
		_add_var(name, var);
	}
private:
	std::unordered_map<std::string, Variable, string_hash, std::equal_to<>> _allGlobalVar;

	void _add_var(std::string_view name, const Variable& var)
	{
		auto iter = _allGlobalVar.find(std::string{name});
		if (iter != _allGlobalVar.end())
		{
			log_err("全局变量已存在：{}", name);
			return;
		}
		_allGlobalVar[std::string{ name }] = var;
	}
	void _set_var(std::string_view name, const Variable& var)
	{
		_allGlobalVar[std::string{ name }] = var;
	}
	void _call_function(std::string_view name, std::vector<Variable>& param)
	{
		auto iter = _allGlobalVar.find(std::string{name});
		if (iter == _allGlobalVar.end())
		{
			log_err("未找到全局变量：{}", name);
			return;
		}
		Variable& var = iter->second;
		Function func{ var };
		func(param);
	}

	// 执行代码库
	void Execute(Segment& seg)
	{
		switch (seg._type)
		{
		case Segment::Type::SET_VARIABLE:
			_set_var(seg._varName, seg._vecParam[0]);
			break;
		case Segment::Type::CALL_FUNCTION:
		{
			// 变量转换
			std::vector<Variable> vec_param;
			for (Variable& var : seg._vecParam)
			{
				if (var.GetType() == Variable::Type::VAR_LOCAL)
				{
					auto iter = _allGlobalVar.find(var.GetString());
					if (iter != _allGlobalVar.end())
					{
						vec_param.push_back(iter->second);
					}
					else
					{
						log_err("不存在的局部变量：{}", var.GetString());
						vec_param.push_back({});
					}
				}
				else
					vec_param.push_back(var);
			}
			_call_function(seg._varName, vec_param);
		}
			break;
		default:
			assert(0);
			break;
		}
	}
};

}

namespace dl
{
	extern Script::Manager* g_script;
}