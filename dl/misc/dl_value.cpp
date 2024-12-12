#include "dl_value.h"

namespace dl
{

	ValueSystem g_value;

	dl::ValueType String2ValueType(std::string_view str)
	{
		if (str == "bool")
			return ValueType::BOOL;
		else if (str == "char")
			return ValueType::CHAR;
		else if (str == "uchar")
			return ValueType::UCHAR;
		else if (str == "short")
			return ValueType::SHORT;
		else if (str == "ushort")
			return ValueType::USHORT;
		else if (str == "int")
			return ValueType::INT;
		else if (str == "uint")
			return ValueType::UINT;
		else if (str == "int64")
			return ValueType::INT64;
		else if (str == "uint64")
			return ValueType::UINT64;
		else if (str == "float")
			return ValueType::FLOAT;
		else if (str == "double")
			return ValueType::DOUBLE;
		else if (str == "pointer")
			return ValueType::POINTER;
		else if (str == "string")
			return ValueType::STRING;
		else if (String::IsBegin(str, "vector<"))
			return ValueType::VECTOR;
		else
			return ValueType::STRUCT;
	}


	dl::ValueType String2ValueTypeEx(std::string_view str)
	{
		std::string_view s1 = String::Range(str, '<', '>');
		return String2ValueType(s1);
	}

	std::string to_string(const Value& v)
	{
		return v.GetString();
	}

	std::string_view to_string(ValueType v)
	{
		switch (v)
		{
		case dl::ValueType::NONE:
			return "null";
		case dl::ValueType::BOOL:
			return "bool";
		case dl::ValueType::CHAR:
			return "char";
		case dl::ValueType::UCHAR:
			return "uchar";
		case dl::ValueType::SHORT:
			return "short";
		case dl::ValueType::USHORT:
			return "ushort";
		case dl::ValueType::INT:
			return "int";
		case dl::ValueType::UINT:
			return "uint";
		case dl::ValueType::INT64:
			return "int64";
		case dl::ValueType::UINT64:
			return "uint64";
		case dl::ValueType::FLOAT:
			return "float";
		case dl::ValueType::DOUBLE:
			return "double";
		case dl::ValueType::POINTER:
			return "pointer";
		case dl::ValueType::STRUCT:
			return "struct";
		case dl::ValueType::STRING:
			return "string";
		case dl::ValueType::VECTOR:
			return "vector";
		case dl::ValueType::MAP:
			return "map";
		default:
			break;
		}
		return "void";
	}

	std::string_view Type2CppType(ValueType v)
	{
		switch (v)
		{
		case dl::ValueType::NONE:
			return "void";
		case dl::ValueType::BOOL:
			return "bool";
		case dl::ValueType::CHAR:
			return "char";
		case dl::ValueType::UCHAR:
			return "unsigned char";
		case dl::ValueType::SHORT:
			return "short";
		case dl::ValueType::USHORT:
			return "unsigned short";
		case dl::ValueType::INT:
			return "int";
		case dl::ValueType::UINT:
			return "unsigned";
		case dl::ValueType::INT64:
			return "int64_t";
		case dl::ValueType::UINT64:
			return "uint64_t";
		case dl::ValueType::FLOAT:
			return "float";
		case dl::ValueType::DOUBLE:
			return "double";
		case dl::ValueType::POINTER:
			return "void*";
		case dl::ValueType::STRUCT:
			return "struct";
		case dl::ValueType::STRING:
			return "std::string";
		case dl::ValueType::VECTOR:
			return "std::vector";
		case dl::ValueType::MAP:
			return "std::map";
		default:
			break;
		}
		return "void";
	}

	std::string Type2CppTypeEx(ValueType v0, ValueType v1)
	{
		return fmt::format("{}<{}>", Type2CppType(v0), Type2CppType(v1));
	}

	/*Value::Value(const Value& b)
	{
		switch (_type)
		{
		case dl::ValueType::NONE;
			break;
		case dl::ValueType::BOOL:
			_bool =
			break;
		case dl::ValueType::CHAR:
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
		case dl::ValueType::POINTER:
			break;
		case dl::ValueType::STRUCT:
			break;
		case dl::ValueType::STRING:
			break;
		case dl::ValueType::VECTOR:
			break;
		case dl::ValueType::MAP:
			break;
		default:
			break;
		}
	}*/

	std::string Value::GetString() const
	{
		switch (_type)
		{
		case dl::ValueType::BOOL:
			return _bool ? "true" : "false";
		case dl::ValueType::CHAR:
			return std::to_string(_char);
		case dl::ValueType::UCHAR:
			return std::to_string(_uchar);
		case dl::ValueType::SHORT:
			return std::to_string(_short);
		case dl::ValueType::USHORT:
			return std::to_string(_ushort);
		case dl::ValueType::INT:
			return std::to_string(_int);
		case dl::ValueType::UINT:
			return std::to_string(_uint);
		case dl::ValueType::INT64:
			return std::to_string(_i64);
		case dl::ValueType::UINT64:
			return std::to_string(_uint64);
		case dl::ValueType::FLOAT:
			return std::to_string(_float);
		case dl::ValueType::DOUBLE:
			return std::to_string(_double);
		case dl::ValueType::POINTER:
			return "TODO this is pointer!";
		case dl::ValueType::STRUCT:
			return "TODO this is struct!";
		case dl::ValueType::STRING:
			return String::AddQuotes(*_string);
		case dl::ValueType::ARRAY:
		case dl::ValueType::VECTOR:
		{
			if (_vector->GetVector().empty())
				return "{}";
			std::string ret;
			ret += '{';
			for (auto& iter : _vector->GetVector())
			{
				ret += ' ';
				ret += iter.GetString();
				ret += ',';
			}
			ret.pop_back();
			ret += " }";
			return ret;
		}
		case dl::ValueType::MAP:
			return "TODO this is map!";
		case dl::ValueType::NONE:
		default:
			break;
		}return "null";
	}


	json Value::GetJson() const
	{
		switch (_type)
		{
		case dl::ValueType::BOOL:
			return ToBool();
		case dl::ValueType::CHAR:
			return ToChar();
		case dl::ValueType::UCHAR:
			return ToUChar();
		case dl::ValueType::SHORT:
			return ToShort();
		case dl::ValueType::USHORT:
			return ToUShort();
		case dl::ValueType::INT:
			return ToInt();
		case dl::ValueType::UINT:
			return ToUInt();
		case dl::ValueType::INT64:
			return ToInt64();
		case dl::ValueType::UINT64:
			return ToUInt64();
		case dl::ValueType::FLOAT:
			return ToFloat();
		case dl::ValueType::DOUBLE:
			return ToDouble();
		case dl::ValueType::STRING:
			return ToString();
		case dl::ValueType::VECTOR:
		{
			json ret;
			for (auto& iter : _vector->GetVector())
				ret.push_back(iter.GetJson());
			return ret;
		}
		case dl::ValueType::POINTER:
		case dl::ValueType::STRUCT:
		case dl::ValueType::MAP:
		case dl::ValueType::NONE:
		default:
			break;
		}
		_log_cast_failed(_type);
		return false;
	}

	void Value::_log_cast_failed(ValueType type) const
	{
		log_err("不能转换到类型：{} -> {}", to_string(_type), to_string(type));
	}

	dl::Value& ValueStruct::GetMember(std::string_view key)
	{
		return _member[std::string{ key }];
	}

	void ValueStruct::AddMember(std::string_view key, Value& v)
	{
		_member[std::string{ key }] = v;
	}


}