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

#ifndef DL_DISABLE_RENDER
#include "dl_type.h"
#include "base/dl_color.h"
#include "math/dl_coor.h"
#include "math/dl_transform.h"

namespace dl
{
class Coor;

class Graphics
{
public:
	Graphics() :
		_z{0},
		_tsf{ nullptr },
		_coor{ nullptr }
	{
		for (auto& iter : _col)
		{
			iter = ColorDef::RED;
		}
		_reset_col_index();
	}
	//-----------------------------基础------------------------------
	void Dot(const Position3& p);
	void Line(const Position3& p0, const Position3& p1);
	void TriangleSolid(const Position3& p0, const Position3& p1, const Position3& p2);

	void Dot2D(const Position2& p);
	void Line2D(const Position2& p0, const Position2& p1);
	void TriangleSolid2D(const Position2& p0, const Position2& p1, const Position2& p2);

	//-----------------------------拓展------------------------------
	//! 三角形
	void Triangle(const Position3& p0, const Position3& p1, const Position3& p2);
	//! 四边形
	void Quad(const Position3& p0, const Position3& p1, const Position3& p2, const Position3& p3);
	//! 四边形 填充
	void QuadSolid(const Position3& p0, const Position3& p1, const Position3& p2, const Position3& p3);
	//! 矩形
	void Rectangle(const Position3& p0, const Position3& p1);
	//! 矩形填充
	void RectangleSolid(const Position3& p0, const Position3& p1);
	//! 多边形
	void Polygon(const std::vector<Position3>& vec_pos);
	//! 多边形 填充（不支持复杂形状，完美绘制需要扫描线之类的算法）
	void PolygonSolid(const std::vector<Position3>& vec_pos);
	//! 正多边形
	/*void Polygon(const std::vector<Position3>& vec_pos)
	{
		for_couple(vec_pos, [&](const Position3& p0, const Position3& p1) {
			Line(p0, p1);
			}, true);
	}*/
	//！正多边形
	void PolygonRegular(Float radius, unsigned n, const Position3& center);
	//-----------------------------其余------------------------------
	void Love();


	//-----------------------------2d------------------------------
	void Triangle2D(const Position2& p0, const Position2& p1, const Position2& p2);
	void Quad2D(const Position2& p0, const Position2& p1, const Position2& p2, const Position2& p3);
	void Quad2D(const dl::Quad& quad)
	{
		Quad2D(quad[0], quad[1], quad[2], quad[3]);
	}
	void QuadSolid2D(const Position2& p0, const Position2& p1, const Position2& p2, const Position2& p3);
	void QuadSolid2D(const dl::Quad& quad)
	{
		QuadSolid2D(quad[0], quad[1], quad[2], quad[3]);
	}

	//! 矩形
	void Rectangle2D(const Position2& p0, const Position2& p1);
	//! 矩形填充
	void RectangleSolid2D(const Position2& p0, const Position2& p1);
	//! 绘制圆
	void Circle(const Position2& p0, Float radius, unsigned num_vertex = 16);

	//! 绘制Coor
	void RenderCoor(Coor* coor, bool to_parent = true);

	/**
	* @brief 带粗度线条
	* @param[in] p0 起点
	* @param[in] p1 终点
	* @param[in] width 线条宽度
	* @param[in] round 圆角两端
	*/
	void StrokeLine(const Position2& p0, const Position2& p1,
		Float width = 1.0_f, bool round = false);

	//------------------------------参数设置--------------------------------
	//! 设置变换
	void SetCoor(Coor* coor) { _coor = coor; }

	//! 设置颜色
	void SetColor(const Color& col)
	{
		for (auto& iter : _col)
			iter = col;
	}
	void SetColor(const std::vector<Color>& col)
	{
		assert(col.size() <= _col.size());
		Each::Copy(_col, col);
	}
	void SetZ(float z)
	{
		_z = z;
	}
private:
	Transform* _tsf;
	Coor* _coor;
	float _z;// 2d的z
	std::array<Color, 4> _col;
	std::array<size_t, 4> _colIndex;

	void _reset_col_index()
	{
		Fill::Sequence(_colIndex, 0);
	}
};

extern Graphics* g_gfx;

}

#endif