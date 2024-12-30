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
#include "memory/dl_buffer.h"


namespace dl
{
class MidiImp;
//! 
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
