/**
* @file		dl_graphics.h
* @brief	图像绘制
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-19
*
*/
#pragma once

#include "dl_type.h"
#include "math/dl_matrix.h"
#include "base/dl_color.h"

namespace dl
{
class Graphics
{
public:
	Graphics():
		_col{ColorDef::WHITE}
	{}
	void Dot(const Position3& p);
	void Line(const Position3& p0, const Position3& p1);
	void Triangle(const Position3& p0, const Position3& p1, const Position3& p2);
	void TriangleSolid(const Position3& p0, const Position3& p1, const Position3& p2);
private:
	Matrix4 _mat;
	Color _col;
};

extern Graphics* g_gfx;

}