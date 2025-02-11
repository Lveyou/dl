/**
* @file		dl_range_erase.h
* @brief	范围移除
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-15
*
* @note		从容器移除元素
*/
#pragma once

#include "base/dl_range_any.h"

#include <algorithm>

//! 移除算法
namespace dl::Erase
{
/**
* @brief 从容器container中移除 最后 匹配到的a元素 之前（包含a）的所有元素，如果没有匹配到，则什么都不做。
* @param container 操作的容器
* @param[in] a 要匹配的元素
* @remarks {"data/image/cat.png", '/'} -> "cat.png"
*/
template<typename T, typename V>
bool HeadFromLast(T& container, const V& a)
{
	auto iter = find(container.rbegin(), container.rend(), a);
	if (iter == container.rend())
		return false;
	container.erase(container.begin(), iter.base());
	return true;
}
/**
* @brief 从容器container中移除 最后 匹配到的a元素 之后（不包含a）的所有元素，如果没有匹配到，则什么都不做。
* @param container 操作的容器
* @param[in] a 要匹配的元素
* @retval 成功移除返回true
* @remarks {"data/image/cat.png", '.'} -> "data/image/cat."
*/
template<typename T, typename V>
bool TailFromLast(T& container, const V& a)
{
	auto iter = find(container.rbegin(), container.rend(), a);
	if (iter == container.rend())
		return false;
	container.erase(iter.base(), container.end());
	return true;
}
/**
* @brief 从容器container中移除 最开始 匹配到的子容器a 之后（不包含a）的所有元素，如果没有匹配到，则什么都不做。
* @param container 操作的容器
* @param[in] a 要匹配的元素
* @remarks {"data/image/cat.png", '.'} -> "data/image/cat."
*/
template<typename T, typename V>
bool TailFromFirst(T& container, const V& a)
{
	auto iter = find(container.begin(), container.end(), a);
	if (iter == container.end())
		return false;
	container.erase(iter, container.end());
	return true;
}
/**
* @brief 从容器container中移除 最开始 匹配到的子容器a 之后（不包含a）的所有元素，如果没有匹配到，则什么都不做。
* @param container 操作的容器
* @param[in] a 要匹配的元素
* @remarks {"data/image/cat.png", '.'} -> "data/image/cat."
*/
template<typename T>
void TailFromFirstSub(T& container, const T& sub)
{
	auto iter_cur = container.begin();
	auto iter_acur = sub.begin();
	auto iter_delete = iter_cur;
	bool isSuccess = false;
	for (iter_cur; iter_cur != container.end();)
	{
		while (*iter_cur == *iter_acur)
		{
			iter_cur++;
			iter_acur++;
			if (iter_acur == sub.end())
			{
				isSuccess = true;
				break;
			}
		}
		if (isSuccess)
			break;
		iter_cur++;
		iter_acur = sub.begin();
		iter_delete = iter_cur;
	}
	if (isSuccess)
		container.erase(iter_delete, container.end());
}
/**
* @brief 从容器a中移除 存在于容器b的元素
*/
template<typename T>
void Match(T& a, const T& b)
{
	for (auto iter = a.begin(); iter != a.end();)
	{
		if (Any::Equal(b, *iter))
			iter = a.erase(iter);
		else
			++iter;
	}
}
/**
* @brief 从容器a中移除 存在于容器b的元素
*/
template<typename T>
T Match(const T& a, const T& b)
{
	T ret;
	for (auto& iter : a)
	{
		if (!Any::Equal(b, iter))
			ret.push_back(b);
	}
	return ret;
}

/**
* @brief 移除子串，第一个
* @retval 成功返回true
*/
template<typename T>
bool HeadSub(T& a, const T& b)
{
	auto iter0 = std::search(a.begin(), a.end(), b.begin(), b.end());
	if (iter0 == a.end())
		return false;
	auto iter1 = iter0;
	std::advance(iter1, b.size());
	a.erase(iter0, iter1);
	return true;
}

/**
* @brief 移除子串，所有
* @retval 返回移除数量
*/
template<typename T>
size_t AllSub(T& a, const T& b)
{
	size_t i = 0;
	while (HeadSub(a, b))
	{
		++i;
	}
	return i;
}

/**
* @brief 移除第一个找到的值
* @param[in] container 操作的容器
* @param[in] v 比较的值
*/
template<typename C, typename V>
bool First(C& container, const V& v)
{
	for (auto iter = container.begin(); iter != container.end(); ++iter)
	{
		if (*iter == v)
		{
			container.erase(iter);
			return true;
		}
	}
	return false;
}

}