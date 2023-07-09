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
	Vector2() :
		_w{ 0 }
	{}
private:
	std::vector<T> _data;
	std::size_t _w;// 宽
	std::vector<T*> _ptrLine; // 行指针
};
}