/**
* @file		dl_table.h
* @brief	2维表
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-27
*
* @note		与Vector2的区别是，每行x可以不同
*/
#pragma once

#include <cstddef>
#include <span>
#include <vector>
#include <cassert>

#include "dl_type.h"
#include "base/dl_range_accumulate.h"

namespace dl
{
//! 二维表（低优先级）
template<typename T>
class Table2
{
public:
	/**
	* @brief 空构造
	*/
	Table2() :
		_w{ 0 }
	{}

	/**
	* @brief 以指定大小构造
	*/
	Table2(const Size& size)
	{
		_init(size);
	}

	/**
	* @brief 以指定大小构造，并传入指针赋值初始化
	*/
	Table2(const Size& size, const T* p)
	{
		_init(size);

		for (size_t i = 0; i < _data.size(); ++i)
		{
			_data[i] = *(p + i);
		}
	}

	/**
	* @brief 调整为指定大小
	* @note 保留原有值 todo
	*/
	void Resize(const Size& size)
	{
		assert(_w == 0);
		_init(size);
	}

	/**
	* @brief 返回第j行
	*/
	std::span<T> operator[](std::size_t j)
	{
		assert(j < _ptrLine.size());
		return { _ptrLine[j], _wLine };
	}
	/**
	* @brief 返回第j行
	*/
	const std::span<T> operator[](std::size_t j) const
	{
		assert(j < _ptrLine.size());
		return { _ptrLine[j], _wLine };
	}

	/**
	* @brief 返回第j行 第i个
	* @note 与传统[]访问一致，先访问行
	*/
	/*T& operator[](std::size_t j, std::size_t i)
	{
		assert(j < _ptrLine.size());
		assert(i < _w);
		return _ptrLine[j][i];
	}*/

	const T& Get(std::size_t j, std::size_t i) const
	{
		assert(j < _ptrLine.size());
		assert(i < _w);
		return _ptrLine[j][i];
	}

	/**
	* @brief 填充值
	*/
	void Fill(const T& v)
	{
		for (auto& iter : _data)
			iter = v;
	}

	/**
	* @brief 插入行
	* @note 会使 y+1
	*/
	void PushBack(std::vector<T>& vec)
	{
		assert(vec.size() == _w);
		_data.insert(_data.end(), vec.begin(), vec.end());
		_rebuild_ptr_line(_ptrLine.size() + 1);
	}


	bool IsEmpty() const { return _data.empty(); }

	const std::byte* GetBuffer() const
	{
		return (const std::byte*)_data.data();
	}

	T* GetData()
	{
		return _data.data();
	}
	
	const T* GetData() const
	{
		return _data.data();
	}

	unsigned GetWidth() const
	{
		return _w;
	}

	unsigned GetHeight() const
	{
		return (unsigned)_ptrLine.size();
	}

	Size GetSize() const
	{
		return { GetWidth(), GetHeight() };
	}
	
	// 由于标准库 size与 length等价，不使用length命令
	unsigned GetSizeMul() const
	{
		return GetWidth() * GetHeight();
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
	std::vector<T*> _ptrLine; // 行指针
	std::vector<std::size_t> _wLine;// 行宽

	void _init(const Size& size)
	{
		_w = size[0];
		_data.resize(Accumulate::Mul(size));
		_rebuild_ptr_line(size[1]);
	}
	// 重建行指针
	void _rebuild_ptr_line(std::size_t h)
	{
		_ptrLine.resize(h);
		for (size_t i = 0; i < _ptrLine.size(); ++i)
			_ptrLine[i] = _data.data() + i;
	}
};


}