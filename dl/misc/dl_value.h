/**
* @file		dl_value.h
* @brief	任意类型
*
*
* @version	1.0
* @author	lveyou
* @date		24-11-21
*
* @note		统一表示类型
*/
#pragma once

#include <vector>

#include "io/dl_log.h"

namespace dl
{
	// 实际类型
	enum class ValueType
	{
		NONE,
		BOOL,
		CHAR,
		UCHAR,
		SHORT,
		USHORT,
		INT,
		UINT,
		INT64,
		UINT64,
		FLOAT,
		DOUBLE,
		POINTER,
		STRUCT,
		STRING,
		ARRAY,
		VECTOR,
		MAP,
	};

	// 任意类型
	class Value
	{
	private:
		union
		{
			bool _bool;
			int _int;
			float _float;
			void* _pointer;

			std::string* _string;
			std::vector<Value*>* _vector;
		};
		ValueType _type;
	public:
		Value() :_type{ ValueType::NONE }
		{}

		ValueType GetType() { return _type; }

		void FromInt(int v)
		{
			_type = ValueType::INT;
			_int = v;
		}
		void FromFloat(float v)
		{
			_type = ValueType::FLOAT;
			_float = v;
		}
		void FromPointer(void* v)
		{
			_type = ValueType::POINTER;
			_pointer = v;
		}
		void FromStruct(const std::vector<Value>& vec)
		{
			_type = ValueType::STRUCT;
			//_vector = new(vec;
		}
		
		int ToInt() const
		{
			assert(_type == ValueType::INT);
			return _int;
		}
		float ToFloat() const
		{
			assert(_type == ValueType::FLOAT);
			return _float;
		}
	};

	inline ValueType String2ValueType(std::string_view str)
	{
		if (str == "int")
			return ValueType::INT;
		else if (str == "float")
			return ValueType::FLOAT;
		else if (str == "bool")
			return ValueType::BOOL;
		else if (str == "string")
			return ValueType::STRING;
		else
			return ValueType::STRUCT;
	}

	inline std::string_view to_string(ValueType v)
	{
		switch (v)
		{
		case dl::ValueType::NONE:
			break;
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
		case dl::ValueType::ARRAY:
			break;
		case dl::ValueType::VECTOR:
			break;
		case dl::ValueType::MAP:
			break;
		default:
			break;
		}
		return "void";
	}
}