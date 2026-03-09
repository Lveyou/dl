/**
* @file		dl_string_n.h
* @brief	定长字符串
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-09
*
* @note		含结束符，pod类型，未初始化行为未定义
*/
#pragma once

#include <cstring>


namespace dl
{
//! 定长字符串
template<size_t N>
class StringN
{
public:
	char operator[](std::size_t i) const
	{
		assert(i < N);
		return _data[i];
	}
	const char* c_str() const
	{
		_back = 0;
		return _data;
	}
	/**
	* @brief 填充值
	*/
	void Fill(char v)
	{
		for (auto& iter : _data)
			iter = v;
	}

	auto begin()
	{
		return _data.begin();
	}
	auto end()
	{
		return _data.end();
	}

	operator std::string() const
	{
		return { _data };
	}

	StringN() = default;

	StringN(const std::string& str)
	{
		size_t n = (std::min)(N, str.size());
		memcpy(_data, str.data(), n);
		_data[n] = 0;
	}
	StringN(const char* str)
	{
		size_t n = (std::min)(N, strlen(str));
		memcpy(_data, str, n);
		_data[n] = 0;
	}
private:
	char _data[N - 1];
	mutable char _back;
};


}