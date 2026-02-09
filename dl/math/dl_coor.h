/**
* @file		dl_coor.h
* @brief	2d坐标系
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-11
*
* @note		右手坐标系与3d一致
* @note		先旋转、再缩放、再平移
* @note		旋转为 +x向+y。从窗口看是顺时针。
* @note		窗口坐标系也就是世界坐标系
* @note		根坐标系 将所有顶点 转换到自己。然后传递矩阵到GPU，说明除了根坐标系都不需要变换矩阵
* @note		GetRoot和ThisToRoot改为非递归形式
*/
#pragma once

#include "dl_type.h"

namespace dl
{
/**
* @brief	2d坐标系
*/
class Coor
{
	friend class Factory;
	friend class VK;
public:
	static Coor* Create(Coor* parent = nullptr);

	Coor* Clone();

	void DtPosition(const Position& dt);
	void DtScale(const Position& dt);
	void DtScale(Float dt);
	void DtRotate(Float dt);

	//! 不提供其他类型重载，避免{}无法判断类型
	void SetPosition(const Position& pos);
	void SetScale(const Position& scale);
	void SetScale(Float scale)
	{
		SetScale({ scale, scale });
	}
	void SetRotate(Float rotate);

	void SetParent(Coor* coor);

	Position GetPosition() const;
	Position GetScale() const;
	Float GetRotate() const;

	Coor* GetParent() const;
	/**
	* @brief 将点 从 自身坐标系 转到 世界坐标系
	*/
	Position ThisToWorld(Position pos) const;

	/**
	* @brief 将点 从 自身坐标系 转到 父坐标系
	*/
	Position ThisToParent(Position pos) const;

	/**
	* @brief 将点 从 世界坐标系 转到 自身坐标系
	*/
	Position WorldToThis(Position pos) const;

	/**
	* @brief 将点 从 父坐标系 转到 自身坐标系
	*/
	Position ParentToThis(Position pos) const;

	/**
	* @brief 将点 从 自身坐标系 转到 根坐标系
	*/
	Position ThisToRoot(Position pos) const;

	/**
	* @brief 获取它的根坐标系
	* @retval 返回对应根坐标系的指针，如果是窗口坐标系，返回nullptr
	*/
	Coor* GetRoot();

	/**
	* @brief 获取它的根坐标系id
	* @retval 返回-1则不是根坐标系
	*/
	int GetRootIndex()
	{
		return _rootIndex;
	}

	~Coor()
	{
		assert(_rootIndex == -1);
	}
private:
	Coor() :
		_position{},
		_scale{ 1.0f, 1.0f },
		_rotate{},
		_cosR{ 1.0f },
		_sinRNag{ 0 },
		_parent{ nullptr },
		_rootIndex{ -1 }
	{
	}
	Position _position;
	Position _scale;
	Float _rotate;
	Float _cosR;
	Float _sinRNag;
	int _rootIndex;	// 非-1是根坐标系，根坐标系parent必须为nullptr
	Coor* _parent;		// 为nullptr时代表窗口坐标系
};

}
