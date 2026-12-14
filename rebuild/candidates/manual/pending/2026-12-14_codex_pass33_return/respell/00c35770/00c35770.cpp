// Leaf: ?FillPlayParameters@CSoundTemplateRecord@@QBEJAAUCSoundPlayParameters@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

struct CSoundTemplateRecord {
    unsigned char  _00[8];
    unsigned short Group;                       // +0x08
    unsigned short PitchSendFaders;                          // +0x0a
    unsigned short GainSendFaders;                         // +0x0c
    unsigned char  _0e;
    unsigned char  Streamed : 1;                   // +0x0f bit 0
    unsigned char  Positional : 1;                 // +0x0f bit 1
    unsigned char  : 0;
    unsigned char  Interruptable : 1;                     // +0x10 bit 0
    unsigned char  HasMinDist : 1;               // +0x10 bit 1
    unsigned char  HasMaxDist : 1;                 // +0x10 bit 2
    unsigned char  Gain;                         // +0x11
    unsigned char  Pitch;                          // +0x12
    unsigned char  PitchVar;                            // +0x13
    float          MinDist;                      // +0x14
    float          MaxDist;                        // +0x18
    unsigned       Priority;                       // +0x1c
    unsigned long  FrequencyDivisor;               // +0x20
    long FillPlayParameters(CSoundPlayParameters& params) const;
};

long CSoundTemplateRecord::FillPlayParameters(CSoundPlayParameters& params) const
{
    params.SetGain((float)Gain * (1.0f / 127.0f));
    params.SetPitch((float)Pitch * 0.01f);
    params.SetPitchVar((float)PitchVar * 0.01f);
    if (HasMinDist)
        params.SetMinDist(MinDist);
    if (HasMaxDist)
        params.SetMaxDist(MaxDist);
    params.SetPriority(Priority);
    float scale;
    if (FrequencyDivisor != 0 && FrequencyDivisor != 0xffffffff)
        scale = 1.0f / (float)FrequencyDivisor;
    else
        scale = 1.0f;
    params.SetProbability(scale);
    params.SetLoopCount(0);
    params.SetGainSendFaders(GainSendFaders);
    params.SetPitchSendFaders(PitchSendFaders);
    params.SetGroup(Group);
    if (Streamed)
        params.SetStreamed(true);
    if (Positional)
        params.SetPositional(true);
    params.SetInterruptable(Interruptable);
    return 0;
}
