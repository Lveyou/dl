/**
* @file		dl_tilemap.h
* @brief	瓦片地图相关算法
*
*
* @version	1.0
* @author	lveyou
* @date		22-06-14
* 
* @note		严格来说，菱形瓦片地图并不是45度，但是可以这样称呼。
*/
#pragma once

//! 瓦片地图
namespace dl::TileMap
{
	//! 矩形瓦片地图
	template<Position TILE_SIZE>
	class Rectangle
	{
	public:
		/**
		* @brief 地图坐标 -> 世界坐标
		*/
		constexpr Position Map2World(const Point& xy)
		{
			return toPosition(xy) * TILE_SIZE;
		}
		constexpr Position Map2World(const PointU& xy)
		{
			return Map2World(toPoint(xy));
		}

		/**
		* @brief 世界坐标 -> 地图坐标
		*/
		constexpr Point World2Map(const Position& pos)
		{
			return toPoint(pos / TILE_SIZE);
		}

		constexpr Position GetSize() { return TILE_SIZE; }
	};

	//! 斜菱形瓦片地图
	template<Position TILE_SIZE>
	class DiamondSlant
	{
	public:
		/**
		* @brief 地图坐标 -> 世界坐标
		*/
		constexpr Position Map2World(const Point& xy)
		{
			return { (xy[1] + xy[0]) * TILE_SIZE[0] / 2.0_f,  (xy[1] - xy[0]) * TILE_SIZE[1] / 2.0_f };
		}

		/**
		* @brief 世界坐标 -> 地图坐标
		*/
		constexpr Point World2Map(const Position& pos)
		{
			Position xy_div = pos / TILE_SIZE;
			return toPoint(Position{ xy_div[0] - xy_div[1] + 0.5_f, xy_div[0] + xy_div[1] - 0.5_f });
		}

		/**
		* @brief 返回包围盒大小，传入地图格子数量
		*/
		constexpr Position GetSizeBound(const Size& size)
		{
			constexpr Position TILE_SIZE_HALF = TILE_SIZE / 2.0_f;
			unsigned sum = size[0] + size[1];
			return TILE_SIZE_HALF * (Float)sum;
		}
	};

	//! 平菱形瓦片地图
	template<Position TILE_SIZE>
	class DiamondFlat
	{
	public:
		/**
		* @brief 地图坐标 -> 世界坐标
		*/
		constexpr Position Map2World(const Point& xy)
		{
			Position pos = { TILE_SIZE[0] * xy[0] , TILE_SIZE[1] / 2 * xy[1] };
			if (xy[1] % 2 != 0)
			{//奇数行向右偏移 w / 2
				pos[0] += TILE_SIZE[0] / 2;
			}
			return pos;
		}

		/**
		* @brief 世界坐标 -> 地图坐标
		*/
		constexpr Point World2Map(const Position& pos)
		{
			constexpr Position TILE_SIZE_HALF = TILE_SIZE / 2.0_f;
			//四分之一矩形面积
			constexpr Float s = Accumulate::Mul(TILE_SIZE_HALF);
			//先计算矩形下标
			Point p = toPoint(pos / TILE_SIZE);
			//在矩形内坐标
			Position p1 = pos - toPosition(p) * TILE_SIZE - TILE_SIZE_HALF;
			//点围成矩形面积
			Float sp = std::fabs(p1[0] * TILE_SIZE_HALF[1])
				+ std::fabs(p1[1] * TILE_SIZE_HALF[0]);
			p[1] *= 2;
			if (s < sp)
			{
				if (p1[0] > 0 && p1[1] > 0)
					return p + Point{ 0, 1 };
				else if (p1[0] < 0 && p1[1] > 0)
					return p + Point{ -1, 1 };
				else if (p1[0] < 0 && p1[1] < 0)
					return p + Point{ -1, -1 };
				else if (p1[0] > 0 && p1[1] < 0)
					return  p + Point{ 0, -1 };
				else
					return p;
			}
			else
			{
				return p;
			}
		}
	};
}
