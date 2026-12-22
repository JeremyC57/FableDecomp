// CSoundPlayParameters::Initialise() -- resets a packed 20-byte parameter record to its defaults through its own setters
// Leaf: ?Initialise@CSoundPlayParameters@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1BC90, 121 bytes of code. The record and its accessors live at 0x00C1BA20..0x00C1BC88.
// Name (descriptive; libpk has no PDB): the class and setter names of libpk/CSoundPlayParameters.h; was landed as CChickenSign::Init (a propagated label).
// Globals: the default range floats @ 0x0139C96C (1.0) and @ 0x0139C970 (30.0), pushed by value.
// Shape: VC7.1 knows the register usage of setters compiled EARLIER in the same TU: the plain word/byte setters touch only eax, so after SetPriority the calls run
//   without reloading ecx from esi (the float setters call __ftol2 and clobber ecx, so each of those is preceded by `mov ecx,esi`). The flag byte is cleared first.
// TU (strong-copy rows, 2026-12-22): Option S. This file also holds the six setters 0x00C1BBC0..0x00C1BC10, whose rows include it. Likely one source file, not proven (no PDB): one
//   address run, and hiding any one of the six bodies gives 123 v 121 bytes. The other setters are only declared; their rows hold them.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"
extern float g_defaultRangeMin;                 // 0x0139C96C
extern float g_defaultRangeMax;                 // 0x0139C970
#pragma auto_inline(off)

long __stdcall EncodeFixed16(float value);
void CSoundPlayParameters::SetPriority(unsigned int value) { PriorityCode = (unsigned short)value; }                 // 0x00C1BBC0
void CSoundPlayParameters::SetLoopCount(int value) { LoopCountCode = (short)value; }                                 // 0x00C1BBD0
void CSoundPlayParameters::SetGainSendFaders(unsigned short value) { GainSendFadersCode = value; }                   // 0x00C1BBE0
void CSoundPlayParameters::SetPitchSendFaders(unsigned short value) { PitchSendFadersCode = (unsigned char)value; }  // 0x00C1BBF0
void CSoundPlayParameters::SetGroup(unsigned int value) { GroupCode = (unsigned short)value; }                       // 0x00C1BC00
void CSoundPlayParameters::SetInterruptable(bool value)                                                              // 0x00C1BC10
{
    if (value) PlaybackFlags |= 1;
    else PlaybackFlags &= ~1;
}
void CSoundPlayParameters::Initialise()                                                                              // 0x00C1BC90
{
    PlaybackFlags = 0;
    SetGain(1.0f);
    SetPitch(1.0f);
    SetPitchVar(0.0f);
    SetMinDist(g_defaultRangeMin);
    SetMaxDist(g_defaultRangeMax);
    SetPriority(1);
    SetLoopCount(0);
    SetGainSendFaders(0);
    SetPitchSendFaders(0);
    SetGroup(0);
    SetInterruptable(true);
    SetProbability(1.0f);
}
