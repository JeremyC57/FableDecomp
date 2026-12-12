// Leaf: ?ApplyTo@CSoundPlayParameterOverride@@QBEXAAUCSoundPlayParameters@@@Z
// C32X s2c: the Codex row with the record as a struct (s2ci declares libpk/CSoundPlayParameters.h `struct`, the spelling of every
// landed caller: reloc_bindings ApplyTo -> 00c20580, witness 00c12940).
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::ApplyTo(CSoundPlayParameters& params) const
{
    if (WhichParams & 0x001)
        params.SetGain(Params.GetGain());
    if (WhichParams & 0x002)
        params.SetPitch(Params.GetPitch());
    if (WhichParams & 0x004)
        params.SetMinDist(Params.GetMinDist());
    if (WhichParams & 0x008)
        params.SetMaxDist(Params.GetMaxDist());
    if (WhichParams & 0x010)
        params.SetPriority(Params.GetPriority());
    if (WhichParams & 0x020)
        params.SetLoopCount(Params.GetLoopCount());
    if (WhichParams & 0x040)
        params.SetGroup(Params.GetGroup());
    if (WhichParams & 0x080)
        params.SetInterruptable(Params.GetInterruptable());
    if (WhichParams & 0x100)
        params.SetPitchVar(Params.GetPitchVar());
    if (WhichParams & 0x200)
        params.SetProbability(Params.GetProbability());

    {
        unsigned short value = params.GetGainSendFaders();
        const unsigned short mask = WhichGainSendFaders;
        value &= ~mask;
        value |= mask & Params.GetGainSendFaders();
        params.SetGainSendFaders(value);
    }
    {
        unsigned short value = params.GetPitchSendFaders();
        const unsigned short mask = WhichPitchSendFaders;
        value &= ~mask;
        value |= mask & Params.GetPitchSendFaders();
        params.SetPitchSendFaders(value);
    }
}