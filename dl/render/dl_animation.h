/**
* @file		dl_animation.h
* @brief	2d帧动画
*
*
* @version	1.0
* @author	lveyou
* @date		25-08-29
*
* @note		
*/
#pragma once

#include "dl_type.h"
#include "render/dl_sprite.h"

namespace dl
{
enum class AnimationFlag
{
	NORMAL,	// 正常播放
	FIRST,	// 始终播放第一帧
	LAST,	// 始终播放最后一帧
};
enum class AnimationState
{
	NORMAL,	// 播放
	PAUSE,	// 暂停
	STOP,	// 停止
};
class Animation
{
public:
	//! 从当前位置开始播放
	void Play(unsigned tkc);
	//! 暂停播放
	void Pause(unsigned tkc);
	//! 停止播放，并回到开始
	void Stop();


	
	void Render(unsigned tkc);

	void PushBack(gcSprite spr);
	void SetFrameTime(unsigned ftime);

	Animation() :
		_countMax{ 0 },
		_speed{ 1.0f },
		_tkcBegin{ 0 },
		_cur{ 0 },
		_count{ 0 },
		_flag{ AnimationFlag::NORMAL },
		_state{ AnimationState::NORMAL }
	{ }
private:
	std::vector<gcSprite> _vecSpr;
	std::vector<unsigned> _vecFtime; // 每一帧的间隔
	unsigned _countMax; // 最大播放次数，0为无限
	float _speed;		// 播放速度
	unsigned _tkcPlayed;// 当前帧已经播放的时间（仅pause记录，用于恢复）

	unsigned _tkcBegin;	// 当前帧播放起始时间
	unsigned _cur;		// 当前帧
	unsigned _count;	// 当前播放次数
	AnimationFlag _flag;
	AnimationState _state;

	unsigned _get_played(unsigned tkc);
};
}
