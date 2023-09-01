/**
* @file		dl_code_writer.h
* @brief	根据一定规则生成C++代码
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-27
*
* @note		
*/
#pragma once

#include "io/dl_log.h"
#include "base/dl_vector2.h"

namespace dl
{
//! 代码作家
class CodeWriter
{
public:
	static std::string Create(const Vector2<std::string>& vec2)
	{
		enum Index : std::size_t
		{
			E_COMMENT,
			E_TYPE,
			E_NAME,
			E_VALUE,
			E_MAX
		};
		// 单值类型
		constexpr std::array<std::string_view, 5> arr_type_single = {
			"int", "unsigned", "float", "double", "string"
		};
		constexpr std::array<std::string_view, 3> arr_type_multi = {
			"array", "vector", "map"
		};
		assert(vec2.GetWidth() >= E_VALUE);// value列可以没有

		std::size_t value_num = vec2.GetWidth() - E_VALUE;// 值数量
		std::size_t tab_num = 0;// 当前tab数
		std::string ret;

		// 写入tab
		auto fn_write_tab = [&]() {
			for(std::size_t i = 0; i < tab_num; ++i)
				ret.push_back('\t');
			};
		// 写入换行
		auto fn_write_endl = [&]() {
				ret.push_back('\n');
			};

		bool is_struct = false;
		using namespace std::literals;
		for (std::size_t j = 0; j < vec2.GetHeight(); ++j)
		{
			const std::string* vec = vec2[j];
			std::string_view comment = vec[E_COMMENT];
			if (Sub::IsBegin(comment, "//"sv))
			{// 注释行写入注释 并跳过
				fn_write_tab();
				ret += comment;
				continue;
			}
			std::string_view type = vec[E_TYPE];
			std::string_view name = vec[E_NAME];

			// 类型解析
			if (Sub::IsBegin(type, "struct"sv))
			{
				if (is_struct)
				{// 上一个结构体

				}
				//
				fn_write_tab();
				ret += type;	fn_write_endl();
				ret += '{';		fn_write_endl();
				++tab_num;
				continue;
			}
			//----------------------------计算值写法-----------------------
			bool no_value = value_num == 0;// 没有值
			// 值类型
			bool is_single = Any::Yes(arr_type_single, [&](std::string_view str) {
				return Sub::IsBegin<std::string_view>(type, str);
				});
			std::string value;	// 值
			if (no_value)
				value = "{}";	// 空构造 
			else
			{
				if (is_single)
				{
					if (type == "string")
						value = fmt::format("\"{}\"", vec[E_VALUE]);// 字符串加引号
					else
						value = vec[E_VALUE];
#ifndef NDEBUG
					// 检查是否有额外配置
					for (std::size_t i = E_VALUE; i < vec2.GetWidth(); ++i)
					{
						if (!vec[E_VALUE + i].empty())
						{
							log_warn("此类型 {}只需要配一个值！在第{}行，第{}列，请检查（下标从0开始）。",
								type, j, i);
							break;
						}
					}
#endif
				}
				else
				{

				}
			}
			// 缺省值
			if (value.empty())
			{
				if (type == "bool")
					value = "false";
				else if(type == "int")
					value = "0";
			}
			// 写入行
			fn_write_tab();
			ret += fmt::format("{}\t{} =\t\t\t{};", type, name, value); fn_write_endl();
		}
		return ret;
	}
};

}
