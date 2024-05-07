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
		_bUseCoor{ true },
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

	//-----------------------------拓展------------------------------
	//! 三角形
	void Triangle(const Position3& p0, const Position3& p1, const Position3& p2)
	{
		_colIndex[0] = 0;
		_colIndex[1] = 1;
		Line(p0, p1);
		_colIndex[0] = 1;
		_colIndex[1] = 2;
		Line(p1, p2);
		_colIndex[0] = 2;
		_colIndex[1] = 0;
		Line(p2, p0);
		_reset_col_index();
	}
	//! 四边形
	void Quad(const Position3& p0, const Position3& p1, const Position3& p2, const Position3& p3)
	{
		_colIndex[0] = 0;
		_colIndex[1] = 1;
		Line(p0, p1);
		_colIndex[0] = 1;
		_colIndex[1] = 2;
		Line(p1, p2);
		_colIndex[0] = 2;
		_colIndex[1] = 3;
		Line(p2, p3);
		_colIndex[0] = 3;
		_colIndex[1] = 0;
		Line(p3, p0);
		_reset_col_index();
	}
	//! 四边形 填充
	void QuadSolid(const Position3& p0, const Position3& p1, const Position3& p2, const Position3& p3)
	{
		_colIndex[0] = 0;
		_colIndex[1] = 1;
		_colIndex[2] = 2;
		TriangleSolid(p0, p1, p2);
		_colIndex[0] = 0;
		_colIndex[1] = 2;
		_colIndex[2] = 3;
		TriangleSolid(p0, p2, p3);
		_reset_col_index();
	}

	//! 矩形
	void Rectangle(const Position3& p0, const Position3& p1)
	{
		Quad(p0, { p1[0], p0[1] }, p1, { p0[0], p1[1] });
	}
	//! 矩形填充
	void RectangleSolid(const Position3& p0, const Position3& p1)
	{
		QuadSolid(p0, { p1[0], p0[1] }, p1, { p0[0], p1[1] });
	}

	//! 多边形
	void Polygon(const std::vector<Position3>& vec_pos)
	{
		for_couple(vec_pos, [&](const Position3& p0, const Position3& p1) {
			Line(p0, p1);
			}, true);
	}
	//! 多边形 填充（不支持复杂形状，完美绘制需要扫描线之类的算法）
	void PolygonSolid(const std::vector<Position3>& vec_pos)
	{
		Position3 center = Accumulate::Add(vec_pos) / (Float)vec_pos.size();
		for_couple(vec_pos, [&](const Position3& p0, const Position3& p1) {
			TriangleSolid(center, p0, p1);
			}, true);
	}
	//! 正多边形
	/*void Polygon(const std::vector<Position3>& vec_pos)
	{
		for_couple(vec_pos, [&](const Position3& p0, const Position3& p1) {
			Line(p0, p1);
			}, true);
	}*/
	//-----------------------------其余------------------------------
	void Love()
	{
		//f(x)=(0.64*sqrt(abs(x))-0.8+1.2^abs(x)*cos(200*x))*sqrt(cos(x))
		std::vector<Position3> vec;
		constexpr float pi_2 = (float)Math::PI(1, 2);
		for (float x = -pi_2; x < pi_2; x += 0.001f)
		{
			float y = (0.64f * sqrtf(std::abs(x)) - 0.8f + std::pow(1.2f, std::abs(x)) * cosf(64 * x)) * sqrtf(cosf(x));
			vec.push_back({ x * 100.0f, (1.0f - y) * 100.0f });
			//Dot(vec.back());
		}

		// 色带分为6步
		size_t i = 0;
		for_couple(vec, [&](const Position3& p0, const Position3& p1) {
			float cur = (float)i / vec.size() * 6.0f;
			Color col;
			if (cur < 1.0f)
				col = { 1.0f, 0.0f, cur, 1.0f };
			else if (cur < 2.0f)
				col = { 2.0f - cur, 0.0f, 1.0f, 1.0f };
			else if (cur < 3.0f)
				col = { 0.0f, cur - 2.0f, 1.0f, 1.0f };
			else if (cur < 4.0f)
				col = { 0.0f, 1.0f, 4.0f - cur, 1.0f };
			else if (cur < 5.0f)
				col = { cur - 4.0f, 1.0f, 0.0f, 1.0f };
			else
				col = { 1.0f, 6.0f - cur, 0.0f, 1.0f };
			SetColor(col);
			++i;
			Line(p0, p1);
			});

	}
	//! 绘制Coor
	void RenderCoor(Coor* coor, bool to_parent = true);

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
	//! _bUseCoor为真时使用
	void SetZ(float z)
	{
		_z = z;
	}
private:
	bool _bUseCoor;// 进行2d变换 
	float _z;// 2d的z
	Transform* _tsf;
	Coor* _coor;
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