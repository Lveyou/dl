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
#include <cassert>
#include <unordered_map>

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
	class Value;
	using ValueStruct = std::unordered_map<std::string, Value>;

	// 任意类型
	class Value
	{
		
	private:
		ValueType _type;
		union
		{
			bool _bool;
			char _char;
			short _short;
			int _int;
			unsigned char _uchar;
			unsigned short _ushort;
			unsigned int _uint;
			int64_t _i64;
			uint64_t _uint64;
			float _float;
			double _double;
			void* _pointer;

			std::string* _string;
			std::vector<Value>* _vector;
			ValueStruct* _umap;
		};
	public:
		Value() :_type{ ValueType::NONE }
		{}
		Value(bool v) { _type = ValueType::BOOL; _bool = v; }
		Value(char v) { _type = ValueType::CHAR; _char = v; }
		Value(short v) { _type = ValueType::SHORT; _short = v; }
		Value(int v) { _type = ValueType::INT; _int = v; }
		Value(unsigned char v) { _type = ValueType::UCHAR; _uchar = v; }
		Value(unsigned short v) { _type = ValueType::USHORT; _ushort = v; }
		Value(unsigned int v) { _type = ValueType::UINT; _uint = v; }
		Value(int64_t v) { _type = ValueType::INT64; _i64 = v; }
		Value(uint64_t v) { _type = ValueType::UINT64; _uint64 = v; }
		Value(float v) { _type = ValueType::FLOAT; _float = v; }
		Value(double v) { _type = ValueType::DOUBLE; _double = v; }
		Value(void* v) { _type = ValueType::POINTER; _pointer = v; }
		Value(const std::string& str)
		{
			_type = ValueType::STRING;
			_string = new std::string(str);
		}
		Value(const std::string_view& str)
		{
			_type = ValueType::STRING;
			_string = new std::string(str);
		}
		Value(const ValueStruct& s)
		{ 
			_type = ValueType::STRUCT;
			_umap = new ValueStruct(s);
		}

		ValueType GetType() { return _type; }

		operator bool() const
		{
			return ToBool();
		}

		std::string GetString() const;
	public:
		template <typename T>
		bool _type_cast(T& ret, ValueType type) const
		{
			switch (_type)
			{
			case dl::ValueType::BOOL:
				ret = static_cast<T>(_bool);
				return true;
			case dl::ValueType::CHAR:
				ret = static_cast<T>(_char);
				return true;
			case dl::ValueType::UCHAR:
				ret = static_cast<T>(_uchar);
				return true;
			case dl::ValueType::SHORT:
				ret = static_cast<T>(_short);
				return true;
			case dl::ValueType::USHORT:
				ret = static_cast<T>(_ushort);
				return true;
			case dl::ValueType::INT:
				ret = static_cast<T>(_int);
				return true;
			case dl::ValueType::UINT:
				ret = static_cast<T>(_uint);
				return true;
			case dl::ValueType::INT64:
				ret = static_cast<T>(_i64);
				return true;
			case dl::ValueType::UINT64:
				ret = static_cast<T>(_uint64);
				return true;
			case dl::ValueType::FLOAT:
				ret = static_cast<T>(_float);
				return true;
			case dl::ValueType::DOUBLE:
				ret = static_cast<T>(_double);
				return true;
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
				break;
			default:
				break;
			}
			_log_cast_failed(type);
			return false;
		}


		bool ToBool() const
		{
			bool ret;
			if (!_type_cast(ret, ValueType::BOOL))
				return false;
			return ret;
		}
		int ToInt() const
		{
			int ret;
			if (!_type_cast(ret, ValueType::INT))
				return false;
			return ret;
		}
		std::string ToString() const
		{
			if (_type != ValueType::STRING)
			{
				_log_cast_failed(ValueType::STRING);
				return {};
			}
			return *_string;
		}
		ValueStruct ToStruct() const
		{
			if (_type != ValueType::STRUCT)
			{
				_log_cast_failed(ValueType::STRUCT);
				return {};
			}
			return  *_umap;
		}
	private:
		void _log_cast_failed(ValueType type) const;
		
	};

	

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

	std::string to_string(const Value& v);
}