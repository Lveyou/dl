/**
* @file		dl_sprite.h
* @brief	2d绘图元素
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-07
*
* @note		SpriteSheet为多个精灵的组合。
* @note		索引左上角为0，顺时针增加。三角形索引为012、023。
* @note		CanvasID和TexID对用户来说，是不用理解含义的
*/
#pragma once

#include "dl_type.h"
#include "memory/dl_memory_pool.h"
#include "math/dl_coor.h"
#include "math/dl_math.h"
#include "math/dl_align.h"

namespace dl
{
// 基础绘图优先显示
constexpr float Z_DEFAULT = 0.0f;		
// ui单独使用优先显示
constexpr float Z_DEFAULT_UI = Math::OffsetOrder(Z_DEFAULT);	
// ui系统使用最后显示
constexpr float Z_DEFAULT_PANEL = Math::OffsetOrder(Z_DEFAULT_UI);

constexpr Float LENGTH_NORMAL = 32.0f;
constexpr Position POS_ZERO = { 0, 0 };
constexpr Position POS_NORMAL = { LENGTH_NORMAL ,LENGTH_NORMAL };
constexpr Quad QUAD_DEFAULT_SPRITE = createQuad(POS_ZERO, POS_NORMAL);
constexpr Position SIZE_DEFAULT_SPRITE = { LENGTH_NORMAL, LENGTH_NORMAL };

using UV = Array<float, 2>;
//! 精灵id
struct SpriteID
{
	std::size_t _tex;	//!< 纹理下标
	std::size_t _rect;//!< 区域下标
	SpriteID() :
		_tex{},
		_rect{}
	{}
	SpriteID(std::size_t tex, std::size_t rect) :
		_tex{ tex },
		_rect{ rect }
	{}
};

inline std::string to_string(const SpriteID& id)
{
	return fmt::format("tex: {}, rect: {}", id._tex, id._rect);
}
//! 2d绘图精灵
class Sprite
{
	friend class VK;
	friend class Factory;
	friend class PoolList<Sprite>;
public:
	enum class Sampler
	{
		NORMAL,
		PIXEL
	};
	enum class Blend
	{
		NORMAL,
		EFFECT,
		GRAY
	};
	/**
	* @brief 绘制
	*/
	void Render();

	float GetOrder() const { return _order; }
	Quad GetQuad() const { return _quad; }
	Coor* GetCoor() const { return _coor; }
	SpriteID GetID() const {return _id;}
	/**
	* @brief 设置绘制顺序，默认为 Constant::Z_DEFAULT
	* @order 要设置的order，越小越靠近屏幕，范围[0, 1)
	*
	* @note 如果order相同，则后调用Render的靠近屏幕
	* （前提是它们属于一个DrawCall，即所在纹理、裁剪、视口、根坐标都相同）
	*/
	void SetOrder(float order);

	void SetQuad(const Quad& quad);
	void DtQuadOffset(const Position& offset)
	{
		_quad += offset;
	}

	/**
	* @brief 根据原图设置quad
	* @note size自动填充
	*/
	void SetQuad(QuadParam& param);
	
	void SetColor(const Color& col);
	void SetColor(const Color& col, size_t index);
	void SetCoor(Coor* coor, bool own = false)
	{ 
		_coor = coor;
		_bOwnCoor = own;
	}
	/**
	* @brief 创建自己拥有的Coor，并指向父Coor
	*/
	void CreateCoor()
	{
		if(!_coor)
		{
			SetCoor(Coor::Create(), true);
		}
		else
		{
			if(_bOwnCoor)
			{
				log_warn("已经具有Coor！");
				return;
			}
			SetCoor(Coor::Create(_coor), true);
		}
	}
	/**
	* @brief 删除自己拥有的Coor
	* @note	若有其他Coor引用自己，则会崩溃
	*/
	void DeleteCoor()
	{
		if (!_bOwnCoor)
			return;
		delete _coor;
		_coor = nullptr;
		_bOwnCoor = false;
	}
	/**
	* @brief 设置采样器，对于像素图来说应该设置为 SamplerType::PIXEL
	*/
	void SetSampler(Sampler type)
	{
		_sampler = (unsigned)type;
	}
	/**
	* @brief 设置混合模式
	*/
	void SetBlend(Blend type)
	{
		_blend = (unsigned)type;
	}

	/**
	* @brief 设置后为ui精灵，会屏蔽order大于自己的ui精灵的pickup响应
	*/
	void SetUI(bool ui)
	{
		_ui = ui;
	}

	/**
	* @brief 设置裁剪（世界坐标系）
	* @note 作为ui子节点时，可能会被自动设置
	*/
	void SetClip(Rect* rect)
	{
		_scissorRect = rect;
	}
	/**
	* @brief 设置亮度
	* @note 颜色通道乘上此值（不会超过1）
	*/
	void SetBright(float bright)
	{
		_bright = bright;
	}

	//! 手动设置uv后，纹理区域id失效
	void SetUV(size_t index, const UV& uv);

	UV GetUV(size_t index);

	//! 是否非透明精灵（四个顶点颜色均为非透明）
	bool IsColorOne();

	//! 是否被鼠标选中
	bool IsPickup();


	//! 返回大小（一般情况下意义上的大小）
	Position GetSize() { return Math::GetQuadSize(_quad); }

	//! 返回锚点（一般情况下意义上的锚点）
	Position GetAnchor() { return -_quad.Get((size_t)Align::Corner::LT); }

	//! 返回颜色
	Color GetColor(size_t i = 0)
	{
		return _col[i];
	}

	//!是否拥有coor
	bool IsOwnCoor() { return _bOwnCoor; }
		
	//! 添加Coor，存在则直接返回
	Coor* AddCoor()
	{
		if (IsOwnCoor())
			return _coor;
		else
		{//为精灵添加一个独立的Coor
			Coor* coor = Coor::Create(_coor);
			SetCoor(coor, true);
			return coor;
		}
	}

	void RenderDebug();

	~Sprite()
	{
#ifndef NDEBUG
		if(_bRender)
			log_err("已调用了绘制，但进行了释放，请持有精灵对象，或使用 RenderSprite创建临时精灵！");
#endif
		if (_bOwnCoor)
			delete _coor;
	}
private:
	Sprite() :
		_coor(nullptr),
		_viewport(nullptr),
		_scissorRect(nullptr),
		_sampler(0),
		_blend{ 0 },
		_bright{ 1.0f },
		_ui(false),
		_bOwnCoor{ false },
		_bRoundPixel{ true },
		_bRender{}
	{}

	Quad _quad; // 64byte
	std::array<Color, 4> _col;// 64byte
	std::array<Position, 4> _uv;// 32byte

	// 默认没有，可以直接指向rootCoor，不拥有资源
	Coor* _coor;
	Position4* _viewport;
	Rect* _scissorRect;
	unsigned _sampler;
	unsigned _blend;
	float _bright; // 亮度

	//id
	SpriteID _id;// 1为纹理区域，可以为-1代表失效（手动指定uv的情况）

	float _order;// 与z等价
	bool _ui;// 影响isPickup，防止穿透
	bool _bOwnCoor;// 拥有coor，为真时析构会delete coor

	bool _bRoundPixel;// 像素取整
	bool _bRender;// 此帧已绘制

#ifndef NDEBUG
	std::string _name;
#endif // NDEBUG
};

using gcSprite = GC<Sprite>;


/**
* @brief	n个精灵的组合，用于帧动画或者保存n个精灵，但一次只显示其中一个
* @note		效率起见，coor与sprite的coor同样设计
*/
class SpriteSheet
{
public:
	SpriteSheet();

	gcSprite operator[](size_t index);

	const gcSprite Get(size_t index) const;
	Coor* GetCoor() { return _coor; }
	unsigned GetFPS() { return _fps; }

	void PushBack(gcSprite spr);
	void SetCoor(Coor* coor, bool own = false);
	void SetOrder(float order);
	void SetFPS(unsigned fps) { _fps = fps; }

	//! 传入下标
	void RenderFrame(size_t index);

	//! 传入帧时间
	void Render(Float dt);

	void Clear() { _allSprite.clear(); }

	~SpriteSheet();
private:
	Coor* _coor;
	bool _bOwnCoor;
	std::vector<gcSprite>  _allSprite;
	Float _t;
	unsigned _fps;
};
}
