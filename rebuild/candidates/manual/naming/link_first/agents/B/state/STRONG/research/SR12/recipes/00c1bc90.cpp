// Leaf: ?Initialise@CSoundPlayParameters@@QAEXXZ
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"
extern float g_defaultRangeMin;                 // 0x0139C96C
extern float g_defaultRangeMax;                 // 0x0139C970
#pragma auto_inline(off)

long __stdcall EncodeFixed16(float value)          // 0x00C1BA20
{
    float scaled = value * 65535.0f;
    return (long)(scaled * 0.0001f);
}
void CSoundPlayParameters::SetGain(float gain) { GainCode = (unsigned char)(long)(gain * 127.0f); }                  // 0x00C1BB20
void CSoundPlayParameters::SetPitch(float pitch) { PitchCode = (unsigned short)(long)(pitch * 100.0f); }             // 0x00C1BB40
void CSoundPlayParameters::SetPitchVar(float pitchVar) { PitchVarCode = (unsigned char)(long)(pitchVar * 100.0f); }  // 0x00C1BB60
void CSoundPlayParameters::SetMinDist(float distance) { MinDistCode = (unsigned short)EncodeFixed16(distance); }     // 0x00C1BB80
void CSoundPlayParameters::SetMaxDist(float distance) { MaxDistCode = (unsigned short)EncodeFixed16(distance); }     // 0x00C1BBA0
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
void CSoundPlayParameters::SetProbability(float probability) { ProbabilityCode = (unsigned short)(long)(probability * 65535.0f); }  // 0x00C1BC70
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
