// CSoundTemplateRecord::FillPlayParameters(CSoundPlayParameters& params) const -- convert a packed sound record (byte volume/pitch/pan, flag bits, frequency) into a play-parameter block through its setters; returns S_OK
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35770, 309 bytes (`ret 4`, HRESULT 0). Audio library code: the manifest label
// "C3DAnimationSequence::InitializeFromChunk" is propagated and wrong (its only caller 0x00C269AF builds the parameter
// block on the stack with 0x00C1BD10 and tests the result with `jl`); class and setter names here are descriptive.
// Callees (all thiscall on the parameter block, 0x00C1BB20..0x00C1BC70): SetGain(float) 0x00C1BB20 (byte +0 = v*127),
// SetPitch(float) 0x00C1BB40 (word +8 = v*100), SetPitchVar(float) 0x00C1BB60 (byte +1 = v*100), SetMinDist(long)
// 0x00C1BB80 / SetMaxDist(long) 0x00C1BBA0 (converted words +0x10/+0x12), SetPriority(long) 0x00C1BBC0 (+0xa),
// SetProbability(float) 0x00C1BC70 (word +0xe = v*65535), SetLoopCount(short) 0x00C1BBD0 (+4), SetGainSendFaders(unsigned
// short) 0x00C1BBE0 (+6), SetPitchSendFaders(unsigned short) 0x00C1BBF0 (byte +3), SetPitchSendFaders(long) 0x00C1BC00 (+0xc),
// SetStreamed(bool) 0x00C1BC30 / SetPositional(bool) 0x00C1BC50 / SetInterruptable(bool) 0x00C1BC10 (bits 1/2/0 of +2).
// Constants: 1/127 0x0129F780, 0.01f 0x01230A5C, 2^32 0x0122DCB4 (unsigned fild fix-up), 1.0f 0x0122DED8.
// Shape: byte fields converted `(float)b * k`; flag bits of +0xf / +0x10 are unsigned char bit fields (`test byte ptr`,
// the last one passed as a bool: `mov cl ; and ecx,0FFFFFF01h`); the frequency divisor is an unsigned long tested
// against 0 and -1 (`1.0f / (float)n`, else 1.0f); word fields pushed as `xor ; mov cx` go to unsigned short
// parameters, the `movzx` one to a long.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c35770 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
