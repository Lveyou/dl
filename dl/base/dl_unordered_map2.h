/**
* @file		dl_unordered_map2.h
* @brief	基于标准库散列表的2维实现
*
*
* @version	1.1
* @author	lveyou
* @date		21-09-05
*
* @note		按 {y, x} -> v 存储，传入是{x, y}
*/
#pragma once

#include <unordered_map>

#include "dl_type.h"

namespace dl
{
//! 2维unordered_map
template <typename K, typename V>
class UnorderedMap2
{
public:
	using K2 = const std::array<K, 2>&;
	/**
	* @brief 返回位置元素，失败返回nullptr
	*/
	V* Get(K2 xy)
	{
		auto iter = _data.find(xy[1]);
		if (iter == _data.end())
			return nullptr;

		auto iter1 = iter->second.find(xy[0]);
		if (iter1 == iter->second.end())
			return nullptr;

		return &iter1->second;
	}

	/**
	*@brief 返回位置元素，如果不存在就构造一个
	*/
	V& Add(K2 xy)
	{
		return _data[xy[1]][xy[0]];
	}

	/**
	*@brief 添加元素，已有返回false
	*/
	bool Add(K2 xy, const V& v)
	{
		auto& iter = _data[xy[1]];
		auto iter1 = iter.insert({ xy[0], v });
		return iter1.second;
	}

	/**
	*@brief 删除位置元素，成功返回true
	*/
	bool Delete(K2 xy)
	{
		auto iter = _data.find(xy[1]);
		if (iter == _data.end())
			return false;

		auto& container = iter->second;
		auto iter1 = container.find(xy[0]);
		if (iter1 == container.end())
			return false;

		container.erase(iter1);
		if (container.empty())
			_data.erase(iter);
		return true;
	}

	//! 返回容器，用于遍历
	auto& GetContainer() { return _data; }

	/**
	* @brief 返回y的数量
	*/
	bool IsEmpty() const
	{
		return _data.empty();
	}

	/**
	* @brief 返回y的数量
	*/
	size_t GetYSize()
	{
		return _data.size();
	}

	/**
	* @brief 返回y的子项数量，没有返回0
	*/
	std::size_t GetXSize(const K& y)
	{
		auto iter = _data.find(y);
		if (iter == _data.end())
			return 0;
		return iter->second.size();
	}
	/**
	* @brief 返回y的容器，失败返回nullptr
	*/
	std::unordered_map<K, V>* GetContainerY(const K& y)
	{
		auto iter = _data.find(y);
		if (iter == _data.end())
			return nullptr;
		return &iter->second;
	}
private:
	std::unordered_map<K, std::unordered_map<K, V>> _data;
};
}
