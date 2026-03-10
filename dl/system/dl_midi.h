/**
* @file		dl_midi.h
* @brief	midi
*
*
* @version	1.0
* @author	lveyou
* @date		24-11-02
*
* @note		基于rtmidi
*/
#pragma once
#include "system/dl_platform.h"

#if DL_PLATFORM != DL_PLATFORM_ANDROID
#include "memory/dl_buffer.h"


namespace dl
{
class MidiImp;
//! midi系统（低优先级）
class Midi
{
public:
	Midi();
	~Midi();

	void Play(BufferView buf);
	void PlayC();
private:
	MidiImp* _imp;
};

extern Midi* g_midi;

}
#endif