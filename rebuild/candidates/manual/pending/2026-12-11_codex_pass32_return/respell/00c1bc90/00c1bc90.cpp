// Leaf: ?Initialise@CSoundPlayParameters@@QAEXXZ
// Flags: /O2 /Oy
// Earlier setter bodies are visible in this libpk translation unit. Their
// preserved registers are used by Initialise; the separate calls exist in retail.
#pragma auto_inline(off)
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

#include "../00c1bb20/00c1bb20.cpp"
#include "../00c1bb40/00c1bb40.cpp"
#include "../00c1bb60/00c1bb60.cpp"
#include "../00c1bb80/00c1bb80.cpp"
#include "../00c1bba0/00c1bba0.cpp"
#include "../00c1bbc0/00c1bbc0.cpp"
#include "../00c1bbd0/00c1bbd0.cpp"
#include "../00c1bbe0/00c1bbe0.cpp"
#include "../00c1bbf0/00c1bbf0.cpp"
#include "../00c1bc00/00c1bc00.cpp"
#include "../00c1bc10/00c1bc10.cpp"
#include "../00c1bc70/00c1bc70.cpp"

extern float g_defaultRangeMin;
extern float g_defaultRangeMax;

void CSoundPlayParameters::Initialise()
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
