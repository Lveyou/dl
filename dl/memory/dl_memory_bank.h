/**
* @file		dl_memory_bank.h
* @brief	内存银行
*
*
* @version	1.0
* @author	lveyou
* @date		22-07-21
*
* @note		使用Get获取一个，直到调用Clear释放所有内存后cur为0
* @note		比较适用每帧重建的对象
* @note		基于realloc的数组增长
*/
#pragma once

namespace dl
{
	//! 连续内存复用
	template<typename T>
	class MemoryBank
	{
	public:
		MemoryBank() :
			_p{ nullptr },
			_cur{ 0 },
			_size{ 0 }
		{
		}

		void Clear()
		{
			//清空后显示析构
			for (size_t i = 0; i < _cur; ++i)
			{
				(_p + i)->~T();
			}
			_cur = 0;
		}

		template<typename... Args>
		T* Get(Args&& ...args)
		{
			_check();
			return new (_p + _cur++) T(args...);
		}

		//! 支持C++迭代写法
		T* begin() { return _p; }
		T* end() { return _p + _cur; }

		~MemoryBank()
		{
			//需要显示析构
			for (size_t i = 0; i < _cur; ++i)
				(_p + i)->~T();
			free(_p);
		}
	private:
		T* _p;
		size_t _cur;//指向下一个空闲位置
		size_t _size;

		void _check()
		{
			//原有内存不会变化
			if (_cur >= _size)
			{
				_size = _size ? _size * 2 : 1;
				_p = (T*)realloc(_p, _size * sizeof(T));
			}
		}
	};

}