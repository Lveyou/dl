/**
* @file		dl_list_mt.h
* @brief	多线程队列
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-04
*
* @note		
*/
#pragma once

#include <list>

namespace dl
{
//! 多线程队列
template<typename T>
struct ListMultiThread
{
	std::mutex _mutex;// 队列锁
	std::list<T> _list;// 先入先出队列
	std::list<T> _listTemp;// 主线程缓冲

	//! 取第一个，或存在则返回true并弹出
	bool PopFront(T& a)
	{
		_mutex.lock();
		if (_list.empty())
		{
			_mutex.unlock();
			if (_listTemp.empty())
				return false;
			else
			{
				a = _listTemp.front();
				_listTemp.pop_front();
				return true;
			}
		}
		a = _list.front();
		_list.pop_front();
		_mutex.unlock();
		return true;
	}

	void Add(const T& buf)
	{
		if (_mutex.try_lock())
		{
			_list.splice(_list.begin(), _listTemp);
			_list.push_back(buf);
			_mutex.unlock();
			return;
		}
		_listTemp.push_back(buf);
	}
	void Add(T&& buf)
	{
		if (_mutex.try_lock())
		{
			_list.splice(_list.begin(), _listTemp);
			_list.push_back(buf);
			_mutex.unlock();
			return;
		}
		_listTemp.push_back(buf);
	}
};
}