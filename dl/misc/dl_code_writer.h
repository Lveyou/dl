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

namespace dl::CodeWriter
{
// 变量类型
enum class VariableType
{
	BASE,	// 基础
	USER,	// 自定义
	ARRAY,	// array
	SINGLE,	// 单值容器
	PAIR,	// 键值对
};
//
// int a = 3;
// Student a = {a,a};
// std::array<int, 3> a = {};
// std::vector<int> a = {};
// std::map<int, int> a = {};

//! 是标准库类型
constexpr bool IsStdType(std::string_view str)
{
	return str == "string"
		|| str == "size_t";
}

//! 如果是标准库类型，则添加std前缀
inline void AddStdNamespace(std::string& str)
{
	if (IsStdType(str))
		str = "std::" + str;
}

//! 类型转写
inline void ReplaceType(std::string& str)
{
	if (str == "uchar")
	{
		str = "unsigned char";
	}
}

// 变量
struct Variable
{
	VariableType _typeVariable;// 变量类型
	std::string _type;// 类型 map<int, int>
	std::string _name;// 变量名 a
	std::string _comment;// 注释
	std::string _value;// 缺省值  1,2	3,4
};
// 结构体
struct Struct
{
	std::string _name;// 类名
	std::string _value;// 变量名
	std::vector<Variable> _allVariable;// 所有成员

	// 使所有变量对齐
	void FormatVariable()
	{
		auto fn_format = [&](int type) {
			// 计算类型最大宽度
			std::size_t w = Select::Max(_allVariable, [&](const Variable& v) {
				const std::string& str = type ? v._name : v._type;
				return str.size();
				});
			if (w % 4 == 0)
				w += 4;
			else
				w = (std::size_t)Math::AlignPow2((unsigned)w, 4u);

			for (Variable& v : _allVariable)
			{
				//------------------- 对齐类型宽度
				std::string& str = type ? v._name : v._type;
				assert(w >= str.size());
				std::size_t num_space = w - str.size();
				std::size_t num_t = num_space / 4;
				if (num_space % 4)
					++num_t;
				for (std::size_t i = 0; i < num_t; ++i)
					str.push_back('\t');
			}
			};
		fn_format(0);
		fn_format(1);
	}
};
// 一段代码
struct Segment
{
	void Output(std::string_view path_name)
	{
		std::string str;
		std::size_t tab_num = 0;// 当前tab数

		// 写入换行
		auto fn_write_endl = [&]() {
			str.push_back('\n');
			};
		// 写入tab
		auto fn_write_tab = [&]() {
			for (std::size_t i = 0; i < tab_num; ++i)
				str += '\t';
			};

		// 头部
		str += "{";		fn_write_endl();
		++tab_num;

		for (Struct& s : _allStruct)
		{
			if (s._name == "//")
			{// 注释行
				fn_write_tab();	str += s._value;	fn_write_endl();
				continue;
			}
			fn_write_tab();	str += s._name;			fn_write_endl();
			fn_write_tab();	str += "{";				fn_write_endl();
			++tab_num;
			
			s.FormatVariable();
			for (Variable& v : s._allVariable)
			{
				fn_write_tab();
				//
				if (v._typeVariable == VariableType::BASE)
				{
					if (v._value.empty())
						str += fmt::format("{}{};", v._type, v._name);
					else
						str += fmt::format("{}{}= {};", v._type, v._name, v._value);
					if (!v._comment.empty())
					{
						str += "// ";
						str += v._comment;
					}
				}
				else if (v._typeVariable == VariableType::USER
					|| v._typeVariable == VariableType::ARRAY
					|| v._typeVariable == VariableType::SINGLE)
				{
					std::string init_list;
					if (v._value.empty())
						init_list = "{}";
					else
						init_list = fmt::format("{{ {} }}", v._value);
					str += fmt::format("{}{}= {};", v._type, v._name, init_list);
				}
				else if (v._typeVariable == VariableType::PAIR)
				{
					// 以空格分隔
					std::vector<std::string> vec_str;
					split(v._value, ' ', vec_str);
					std::string init_list = "{";
					for (auto& iter : vec_str)
					{
						init_list += "{ ";
						init_list += iter;
						init_list += "}, ";
					}
					init_list += "};";
					str += fmt::format("{}{}= {};", v._type, v._name, init_list);
				}
				else
					assert(0);
				
				fn_write_endl();
			}
			--tab_num;
			fn_write_tab(); str += "}";				fn_write_endl();
		}

		// 成员函数
		fn_write_tab(); str += "void Save(StreamOutput& s)";	fn_write_endl();
		fn_write_tab(); str += "{";								fn_write_endl();
		++tab_num;
		for (Struct& s : _allStruct)
		{
			for (Variable& v : s._allVariable)
			{
				fn_write_tab();	str += fmt::format("s.Write(&{}.{});", s._value, v._name);
				fn_write_endl();
			}
		}
		--tab_num;
		fn_write_tab(); str += "}";								fn_write_endl();

		//
		fn_write_tab(); str += "void Load(StreamInput& s)";		fn_write_endl();
		fn_write_tab(); str += "{";								fn_write_endl();
		++tab_num;
		for (Struct& s : _allStruct)
		{
			for (Variable& v : s._allVariable)
			{
				fn_write_tab();	str += fmt::format("s.Read(&{}.{});", s._value, v._name);
				fn_write_endl();
			}
		}
		--tab_num;
		fn_write_tab(); str += "}";								fn_write_endl();

		// 结束
		--tab_num;
		fn_write_tab(); str += "}";								fn_write_endl();

		File::SaveBuffer(CreateBufferView(str), path_name);
	}

	std::vector<Struct> _allStruct;// 所有成员
};

static Segment* Create(const Vector2<std::string>& vec2)
{
	Segment* ret = new Segment;

	enum Index : std::size_t
	{
		E_COMMENT,
		E_TYPE,
		E_NAME,
		E_VALUE,
		E_MAX
	};
	// 单值类型
	constexpr std::array<std::string_view, 6> arr_type_single = {
		"bool", "int", "unsigned", "float", "double", "string"
	};
	//constexpr std::array<std::string_view, 3> arr_type_multi = {
	//	"array", "vector", "map"
	//};
	assert(vec2.GetWidth() >= E_VALUE);// value列可以没有

	bool no_value = (vec2.GetWidth() - E_VALUE) == 0;// 值数量
	bool is_struct = false;
	Struct s;
	using namespace std::literals;
	for (std::size_t j = 0; j < vec2.GetHeight(); ++j)
	{
		const std::string* vec = vec2[j];
		std::string_view comment = vec[E_COMMENT];
		if (Sub::IsBegin(comment, "//"sv))
		{// 注释行写入注释 并跳过
			Struct s;
			s._name = "//";
			s._value = comment;
			ret->_allStruct.push_back(s);
			continue;
		}
		std::string_view type = vec[E_TYPE];
		std::string_view name = vec[E_NAME];

		// 类型解析
		if (Sub::IsBegin(type, "struct"sv))
		{
			if (is_struct)
			{// 上一个结构体结束
				ret->_allStruct.push_back(s);
			}
			else
				is_struct = true; 
			// 新结构体
			s._name = type;
			s._value = name;
			s._allVariable.clear();
			continue;
		}
		//----------------------------计算值写法-----------------------
		// 单个值
		bool is_single = true;
		// 包含逗号
		if (Sub::IsSub(type, ","sv))
			is_single = false;
		else
		{// 单个就能初始化的
			is_single = Any::Yes(arr_type_single, [&](std::string_view str) {
				return Sub::IsBegin<std::string_view>(type, str);
				});
		}
		Variable v;	// 值
		std::string_view value = vec[E_VALUE];
		v._comment = comment;
		v._name = name;
		v._value = value;
		// 单个值
		if (is_single)
		{
			v._type = type; 
			AddStdNamespace(v._type);
			ReplaceType(v._type);
			v._typeVariable = VariableType::BASE;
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
			// 如果包含逗号则转换为array
			std::vector<std::string> vec_str;
			split(std::string{ type }, ',', vec_str);
			if (vec_str.size() >= 2)
			{
				AddStdNamespace(vec_str[0]);
				ReplaceType(vec_str[0]);
				if(vec_str[1] == "n")
					v._type = fmt::format("std::vector<{}>", vec_str[0]);
				else
					v._type = fmt::format("std::array<{}, {}>", 
						vec_str[0], vec_str[1]);
				v._typeVariable = VariableType::ARRAY;
			}
		}
		// 写入行
		s._allVariable.push_back(v);
	}
	return ret;
}
}


//// 缺省值
		//if (value.empty())
		//{
		//	if (type == "bool")
		//		value = "false";
		//	else if (type == "int")
		//		value = "0";
		//}