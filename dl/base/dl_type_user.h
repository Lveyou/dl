/**
* @file		dl_type_user.h
* @brief	常用类型
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-16
*
* @note
*/
#pragma once

#include <string>
#include <array>

namespace dl
{
//! 绘图信息2d
struct RenderInfo2D
{
	size_t _numDrawCall;			//!< drawcall数量
	size_t _numDrawCallTranslucent;//!< 半透明drawcall数量
	size_t _numSprite;				//!< 绘制精灵数量
	size_t _numSpriteTranslucent;	//!< 绘制半透明精灵数量
	size_t _numSwitchPso;			//!< PSO切换次数
	std::array<size_t, /*NUM_GFX*/16> _numGfx;//!< GFX顶点数
	RenderInfo2D() :
		_numDrawCall(0),
		_numDrawCallTranslucent(0),
		_numSprite(0),
		_numSpriteTranslucent(0),
		_numSwitchPso{ 0 },
		_numGfx{}
	{}
};
//! 绘图信息3d
struct RenderInfo3D
{
	size_t _numDrawCall;			//!< drawcall数量
	size_t _numActor;				//!< actor数量
	size_t _numLightDir;			//!< 平行光
	size_t _numLightDot;			//!< 点光源
	size_t _numLightSpot;			//!< 聚光灯
	RenderInfo3D() :
		_numDrawCall(0),
		_numActor(0),
		_numLightDir(0),
		_numLightDot(0),
		_numLightSpot(0)
	{}
};

//! 设备属性
struct DeviceInfo
{
	std::string _namePC;
	struct
	{
		std::string _name;
	}_monitor;	//!< 显示器
};



}