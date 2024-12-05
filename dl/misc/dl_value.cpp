#include "dl_value.h"

namespace dl
{

	std::string to_string(const Value& v)
	{
		return v.GetString();
	}

	std::string Value::GetString() const
	{
		switch (_type)
		{
		case dl::ValueType::BOOL:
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
			return std::to_string(ToInt());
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
		case dl::ValueType::ARRAY:
			break;
		case dl::ValueType::VECTOR:
			break;
		case dl::ValueType::MAP:
			break;
		case dl::ValueType::NONE:
		default:
			break;
		}return "null";
	}


	void Value::_log_cast_failed(ValueType type) const
	{
		log_err("不能转换到类型：{} -> {}", to_string(_type), to_string(type));
	}

}