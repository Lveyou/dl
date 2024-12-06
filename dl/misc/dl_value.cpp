#include "dl_value.h"

namespace dl
{
	ValueSystem g_value;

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
		case dl::ValueType::ARRAY:
			return "array";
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
		case dl::ValueType::ARRAY:
			return "std::array";
		case dl::ValueType::VECTOR:
			return "std::vector";
		case dl::ValueType::MAP:
			return "std::map";
		default:
			break;
		}
		return "void";
	}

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
			return *_string;
		case dl::ValueType::ARRAY:
			return "TODO this is array!";
		case dl::ValueType::VECTOR:
			return "TODO this is vector!";
		case dl::ValueType::MAP:
			return "TODO this is map!";
		case dl::ValueType::NONE:
		default:
			break;
		}return "null";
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