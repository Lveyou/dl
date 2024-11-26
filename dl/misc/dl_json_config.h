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
class JsonConfig
{
public:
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

		std::string type;
		if (!Json::Get(j, "type", type))
			return false;

		//_nodeRoot = _parse_node(j);
		return true;
	}

	/**
	* @brief 生成C++代码
	* @note
	*/
	std::string GenerateCode() { return "TODO"; }

private:
	Node* _nodeRoot;

	Node* _parse_node(json& j, std::string_view var)
	{
		Node* node = new Node;
		node->_var = var;
		Json::Get(j, "name", node->_name);
		Json::Get(j, "desc", node->_desc);
		json j_value;
		std::string type;
		Json::Get(j, "type", type);
		node->_value = _parse_value(j_value, type);
		return node;
	}

	Value _parse_value(json& j, std::string_view type)
	{
		Value ret;
		ValueType value_type = String2ValueType(type);

		try
		{
			switch (value_type)
			{
			case dl::ValueType::BOOL:
				ret.FromInt(j.get<bool>());
				break;
			case dl::ValueType::CHAR:
				ret.FromInt(j.get<char>());
				break;
			case dl::ValueType::UCHAR:
				break;
			case dl::ValueType::SHORT:
				break;
			case dl::ValueType::USHORT:
				break;
			case dl::ValueType::INT:
				break;
			case dl::ValueType::UINT:
				break;
			case dl::ValueType::INT64:
				break;
			case dl::ValueType::UINT64:
				break;
			case dl::ValueType::FLOAT:
				break;
			case dl::ValueType::DOUBLE:
				break;
			case dl::ValueType::STRUCT:
			{
				std::vector<Value> vec_node;
				for (auto& iter : j)
				{
					Node* node = _parse_node(iter, "struct_x");
					Value v;
					v.FromPointer(node);
					vec_node.push_back(v);
				}
				ret.FromStruct(vec_node);
			}
				break;
			case dl::ValueType::STRING:
				break;
			case dl::ValueType::ARRAY:
				break;
			case dl::ValueType::VECTOR:
				break;
			case dl::ValueType::MAP:
				break;
			case dl::ValueType::NONE:
			default:
				assert(0);
				break;
			}
		}
		catch (nlohmann::detail::exception& e)
		{
			log_err("json类型转换失败，请检查配置:（{}）\n"
			"{}\n"
			"{}", type, j.dump(4), e.what());
		}
			
		return ret;
	}
};
}