#include "dl_json_config.h"

namespace dl
{

	std::string JsonConfig::GenerateCode()
	{
		std::string str;
		std::size_t tab_num = 0;// 当前tab数

		// 写入换行
		auto endl = [&]() {
			str.push_back('\n');
			};
		// 写入tab
		auto tab = [&]() {
			for (std::size_t i = 0; i < tab_num; ++i)
				str += '\t';
			};

		auto fn_struct = [&](auto&& fn_value, Value& v)->void {
			ValueStruct s = v.ToStruct();
			for (auto& iter : s.GetMemberAll())
			{
				fn_value(fn_value, iter.second);
			}
			};

		auto fn_value = [&](auto&& fn_value, Value& v)->void {
			if (v.GetType() == ValueType::NONE)
				return;
			if (v.GetType() == ValueType::STRUCT)
			{
				ValueStruct s = v.ToStruct();
				std::string type = s.GetMember("type").ToString();
				ValueType v_type = String2ValueType(type);
				std::string str_name = s["name"].ToString();
				std::string str_desc = s["desc"].ToString();
				std::string str_div = str_desc.empty() ? "" : " -> ";

				if (v_type == ValueType::NONE)
				{
					return;
				}
				else if (v_type == ValueType::STRUCT)
				{
					tab();	str += fmt::format("//! {}{}{}", str_name, str_div, str_desc);	endl();
					tab();	str += fmt::format("struct {}", type);	endl();
					tab();	str += "{";	endl();
					++tab_num;

					fn_struct(fn_value, s["value"]);
					--tab_num;
					tab();	str += fmt::format("}}{};", s.GetName());	endl();
				}
				else if(v_type == ValueType::VECTOR)
				{
					ValueType v_type_ex = String2ValueTypeEx(type);
					tab();	str += fmt::format("{} {} = {};//! {}{}{}",
						Type2CppTypeEx(v_type, v_type_ex), s.GetName(), s["value"].GetString(),
						str_name, str_div, str_desc);	endl();
				}
				else
				{
					tab();	str += fmt::format("{} {} = {};//! {}{}{}", 
						Type2CppType(v_type), s.GetName(), s["value"].GetString(),
						str_name, str_div, str_desc);	endl();
				}
			}
			/*else
			{
				tab();	str += v.GetString();	endl();
			}*/
		};

		fn_value(fn_value, _root);
		return str;
	}


	std::string JsonConfig::GenerateConfigUser()
	{
		json j;
		auto fn_struct = [&](auto&& fn_value, json& j_this, Value& v)->void {
			ValueStruct s = v.ToStruct();
			for (auto& iter : s.GetMemberAll())
			{
				fn_value(fn_value, j_this, iter.second);
			}
			};

		auto fn_value = [&](auto&& fn_value, json& j_parent, Value& v)->void {
			if (v.GetType() == ValueType::NONE)
				return;
			if (v.GetType() == ValueType::STRUCT)
			{
				ValueStruct s = v.ToStruct();
				std::string type = s.GetMember("type").ToString();
				ValueType v_type = String2ValueType(type);
				if (v_type == ValueType::NONE)
				{
					return;
				}
				else if (v_type == ValueType::STRUCT)
				{
					std::string str_name = s["name"].ToString();
					std::string str_desc = s["desc"].ToString();

					json& j_this = j_parent[s.GetName()];
					log_msg("构造 {}", s.GetName());
					j_this["__name"] = str_name;
					j_this["__desc"] = str_desc;

					fn_struct(fn_value, j_this, s["value"]);
				}
				else
				{
					std::string str_name = s["name"].ToString();
					std::string str_desc = s["desc"].ToString();

					json& j_this = j_parent[s.GetName()];
					log_msg("构造 {}", s.GetName());
					j_this["__name"] = str_name;
					j_this["__desc"] = str_desc;
					j_this["type"] = Type2CppType(v_type);
					j_this["value"] = s["value"].GetJson();
				}
			}
			};

		fn_value(fn_value, j, _root);
		return j["root"].dump(4);
	}

	dl::Value JsonConfig::_parse_node(json& j, std::string_view var)
	{

		Node node;
		node._var = var;

		Json::DisableLog l;
		Json::Get(j, "name", node._name);
		Json::Get(j, "desc", node._desc);

		std::string type;
		Json::Get(j, "type", type);

		json j_value;
		Json::Get(j, "value", j_value);
		node._value = _parse_value(j_value, type);

		ValueStruct s{ var };
		s["type"] = type;
		s["name"] = node._name;
		s["desc"] = node._desc;
		s["value"] = node._value;

		return s;
	}

	dl::Value JsonConfig::_parse_value(json& j, std::string_view type)
	{
		ValueType value_type = String2ValueType(type);
		try
		{
			switch (value_type)
			{
			case dl::ValueType::BOOL:
				return j.get<bool>();
			case dl::ValueType::CHAR:
				return j.get<char>();
			case dl::ValueType::UCHAR:
				return j.get<unsigned char>();
			case dl::ValueType::SHORT:
				return j.get<short>();
			case dl::ValueType::USHORT:
				return j.get<unsigned short>();
			case dl::ValueType::INT:
				return j.get<int>();
			case dl::ValueType::UINT:
				return j.get<unsigned int>();
			case dl::ValueType::INT64:
				return j.get<int64_t>();
			case dl::ValueType::UINT64:
				return j.get<uint64_t>();
			case dl::ValueType::FLOAT:
				return j.get<float>();
			case dl::ValueType::DOUBLE:
				return j.get<double>();
			case dl::ValueType::STRUCT:
			{
				g_value.RegisterStruct(type);
				ValueStruct s{ type };
				std::string str = j.dump(4);
				for (auto& iter : j.items())
				{
					Value v = _parse_node(iter.value(), iter.key());
					s[iter.key()] = v;
				}
				return s;
			}
			break;
			case dl::ValueType::STRING:
				return j.get<std::string>();
			case dl::ValueType::VECTOR:
			{
				ValueType type_ex = String2ValueTypeEx(type);
				ValueVector vec{ type_ex };
				for (auto& iter : j.items())
				{
					Value v = _parse_value(iter.value(), String::Range(type, '<', '>'));
					vec.PushBack(v);
				}
				return vec;
			}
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


		return {};
	}

}