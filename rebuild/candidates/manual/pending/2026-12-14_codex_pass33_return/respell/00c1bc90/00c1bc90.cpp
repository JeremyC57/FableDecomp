// Leaf: ?Initialise@CSoundPlayParameters@@QAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

// Inline-budget: the packed setters after SetPriority preserve ECX through 00C1BC70.
// VC7.1 needs the actual short setter bodies visible, with inlining disabled.
#ifdef _MSC_VER
#pragma auto_inline(off)
#define KEEP_SETTER inline __declspec(noinline)
#else
#define KEEP_SETTER inline
#endif

KEEP_SETTER void CSoundPlayParameters::SetPriority(unsigned int n) { PriorityCode=(unsigned short)n; }
KEEP_SETTER void CSoundPlayParameters::SetLoopCount(int n) { LoopCountCode=(short)n; }
KEEP_SETTER void CSoundPlayParameters::SetGainSendFaders(unsigned short n) { GainSendFadersCode=n; }
KEEP_SETTER void CSoundPlayParameters::SetPitchSendFaders(unsigned short n) { PitchSendFadersCode=(unsigned char)n; }
KEEP_SETTER void CSoundPlayParameters::SetGroup(unsigned int n) { GroupCode=(unsigned short)n; }
KEEP_SETTER void CSoundPlayParameters::SetInterruptable(bool set)
{
    if(set) PlaybackFlags |= 1; else PlaybackFlags &= ~1;
}
#undef KEEP_SETTER

extern float g_defaultRangeMin;
extern float g_defaultRangeMax;
void CSoundPlayParameters::Initialise()
{
    PlaybackFlags=0;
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
