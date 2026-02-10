/**
* @file		dl_vector_reuse.h
* @brief	复用容器，避免元素重分配，但会一直占用内存
*
*
* @version	1.0
* @author	lveyou
* @date		26-02-10
*
* @note		
*/
#pragma once

#include <vector>
#include <cassert>

namespace dl
{
	//! 位容器
	template<typename T>
	class VectorReuse
	{
	public:
		void Reset()
		{
			_i = 0;
		}
		T* Find(const T& b)
		{
			for (size_t i = 0; i < _i; ++i)
			{
				if (*_data[i] == b)
					return _data[i];
			}
			return nullptr;
		}
		void Add(const T& b)
		{
			if (_i >= _data.size())
			{
				_data.push_back(new T(b));
				++_i;
			}
			else
				*_data[_i++] = b;
		}
		auto begin()
		{
			return _data.data();
		}
		auto end()
		{
			return _data.data() + _i;
		}

		VectorReuse() :
			_i{ 0 }
		{
		}
		~VectorReuse()
		{
			for (auto& iter : _data)
			{
				if(iter == nullptr)
					break;
				delete iter;
			}
		}
	private:
		std::vector<T*> _data;
		size_t _i; // 下一次位置
	};


}
