#include "dl_animation.h"

namespace dl
{

void Animation::Play(unsigned tkc)
{
	_state = AnimationState::NORMAL;
	if (_tkcPlayed <= tkc)
	{
		_tkcBegin = tkc - _tkcPlayed;
	}
	else
	{
		assert(0);
		_tkcBegin = tkc;
	}
}

void Animation::Pause(unsigned tkc)
{
	_state = AnimationState::PAUSE;
	_tkcPlayed = _get_played(tkc);
}

void Animation::Stop()
{
	_state = AnimationState::STOP;
}

void Animation::Render(unsigned tkc)
{
	if (_vecSpr.empty())
		return;
	if (_flag == AnimationFlag::FIRST)
	{
		_vecSpr[_cur]->Render();
		return;
	}
	else if (_flag == AnimationFlag::LAST)
	{
		_vecSpr.back()->Render();
		return;
	}
	if (_countMax && _count >= _countMax)
		return;
	if (tkc < _tkcBegin)
	{// 时间倒流
		assert(0);
		_vecSpr[_cur]->Render();
		return;
	}

	if (_state == AnimationState::PAUSE)
	{
		_vecSpr[_cur]->Render();
		return;
	}
	else if (_state == AnimationState::STOP)
	{
		_cur = 0;
		_tkcBegin = tkc;
		_vecSpr[0]->Render();
		return;
	}

	do
	{
		unsigned ftime = _vecFtime[_cur];
		unsigned d = _get_played(tkc);
		if (d >= ftime)
		{
			// 下一帧
			++_cur;

			if (_cur < _vecSpr.size())
			{
				_tkcBegin += ftime;
			}
			else
			{// 循环完一次
				_tkcBegin = _vecFtime[0];
				_cur = 0;
				++_count;
				if (_count >= _countMax)
					return;
			}
		}
		else
			break;
	} while (true);

	_vecSpr[_cur]->Render();
}

void Animation::PushBack(gcSprite spr)
{
	_vecSpr.push_back(spr);
}

void Animation::SetFrameTime(unsigned ftime)
{
	for (auto& iter : _vecFtime)
	{
		iter = ftime;
	}
}

unsigned Animation::_get_played(unsigned tkc)
{
	if (tkc < _tkcBegin)
	{
		assert(0);
		return 0;
	}
	return tkc - _tkcBegin;
}

}