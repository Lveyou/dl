/**
* @file		dl_vector2.h
* @brief	2维vector
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-09
*
* @note		提供行指针，避免乘法计算
* @note		设计为深拷贝，与std::vector一致
*/
#pragma once


namespace dl{

template<typename T>
class Vector2
{
public:
	/**
	* @brief 空构造
	*/
	Vector2() :
		_w{ 0 }
	{}

	/**
	* @brief 以指定大小构造
	*/
	Vector2(const Size& size)
	{
		_w = size[0];
		_data.resize(Accumulate::Mul(size));
		_ptrLine.resize(size[1]);
		for (size_t i = 0; i < _ptrLine.size(); ++i)
		{
			_ptrLine[i] = _data.data() + i;
		}
	}

	/**
	* @brief 填充值
	*/
	void Fill(const T& v)
	{
		for (auto& iter : _data)
			iter = v;
	}

	std::byte* GetBuffer()
	{
		return (std::byte*)_data.data();
	}

	T* GetData()
	{
		return _data.data();
	}

	unsigned GetWidth()
	{
		return _w;
	}

	unsigned GetHeight()
	{
		return (unsigned)_ptrLine.size();
	}

	Size GetSize()
	{
		return { GetWidth(), GetHeight() };
	}

	size_t GetSizeByte()
	{
		return _data.size() * sizeof(T);
	}

	auto begin()
	{
		return _data.begin();
	}
	auto end()
	{
		return _data.end();
	}
private:
	std::vector<T> _data;
	std::size_t _w;// 宽
	std::vector<T*> _ptrLine; // 行指针
};


}