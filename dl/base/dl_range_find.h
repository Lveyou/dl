/**
* @file		dl_range_find.h
* @brief	查找
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-22
*
* @note		
*/
#pragma once

//! 查找算法
namespace Find
{
/**
* @brief find，返回下标
* @note 失败返回-1
*/
template<typename T, typename V>
size_t FirstIndex(const T& container, const V& v)
{
	for (size_t i = 0; i < container.size(); ++i)
	{
		if (container[i] == v)
		{
			return i;
		}
	}
	return -1;
}
}