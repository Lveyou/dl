/**
* @file		dl_model_common.h
* @brief	模型类
*
*
* @version	1.0
* @author	lveyou
* @date		22-08-23
*
* @info		Model公用类型
*/
#pragma once

namespace dl
{

//模型三角形范围
struct ModelTriangleRange
{
	size_t _countTriangle;
	size_t _offsetIndex;

	ModelTriangleRange() :
		_countTriangle{ 0 },
		_offsetIndex{ 0 }
	{}

};

//子模型（对于Model类）
struct ModelSub
{
	ModelTriangleRange _range;
	size_t _idPrimitive;//0代表默认

	ModelSub() :
		_idPrimitive{ 0 }
	{}
};

}
