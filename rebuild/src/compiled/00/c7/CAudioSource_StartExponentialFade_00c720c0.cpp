// CAudioSource::StartExponentialFade(__int64 now, float duration) -- start an exponential gain fade of `duration` seconds: the fade length in clock ticks, the per-tick log decay -ln(32768)/ticks (1.0 for an empty fade) and the end time
// Leaf: ?StartExponentialFade@CAudioSource@@QAEX_JM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C720C0, length 111 bytes, ret 0Ch. Callee: __ftol2 0x00BFEA70; the log is the x87 intrinsic (fldln2 ; fyl2x)
//   over the double 32768.0 (0x012A2428). Four callers (0x00C7232E, 0x00C7234A, 0x00C72403, 0x00C72F02).
// Layout (descriptive; no PDB class for the libpk OpenAL source): the landed CAudioSource model of
//   CAudioSource::InitializeProperties 0x00C72AF0 (Flags +0x28, FadeGain +0x30, SourceId +0x58, FadeEndTime +0x68,
//   PitchEndTime +0x78), extended with FadeRate +0x34, Pitch +0x3C, FadeTicks +0x70 and PitchPeriod +0x80. The audio
//   clock rate is the __int64 0x0139CA20.
// Shape: FadeTicks is stored straight from __ftol2 and copied into a named __int64 local (homed in the frame for the fild, its low
//   word kept in ecx for the end-time add); the tick count as a FLOAT local `length` gives retail's dword zero and compare order
//   (`fld [0.0f] ; fld st(1) ; fucompp`), and dividing the float-cast log by it keeps the whole quotient in float, so the
//   compared and the divided value are one x87 candidate that stays on the stack until the if/else merge (retail 0x00C72106
//   `fdiv st,st(1)` + 0x00C7211A `fstp st(0)`). A double length gives a qword zero; `(float)length != 0.0f` on a double flips the
//   compare order; `log(..) / length` promotes length to double, so the float dies at the division (`fdivrp`, a pop in each arm).
extern "C" double __cdecl log(double x);
#pragma intrinsic(log)

#include "engine/CodaCaps.h"   // g_SalCaps 0x0139C988 (RefTimeTicksPerSec 0x0139CA20)

struct SPitchProperties {
    float m_time;                                        // +0x00 seconds
    float m_rate;                                        // +0x04
};

struct CAudioSource {
    unsigned char  _pad00[0x28];
    unsigned long  Flags;                                // +0x28
    unsigned char  _pad2c[4];
    float          FadeGain;                             // +0x30
    float          FadeRate;                             // +0x34 (gain change per tick)
    unsigned char  _pad38[4];
    float          Pitch;                                // +0x3C
    unsigned char  _pad40[0x18];
    unsigned long  SourceId;                             // +0x58
    unsigned char  _pad5c[0xc];
    __int64        FadeEndTime;                          // +0x68
    __int64        FadeTicks;                            // +0x70
    __int64        PitchEndTime;                         // +0x78
    __int64        PitchPeriod;                          // +0x80
    void SetPitchProperties(const SPitchProperties* pitch, __int64 now);
    void StartExponentialFade(__int64 now, float duration);
    void StartLinearFade(__int64 now, float duration);
};

void CAudioSource::StartExponentialFade(__int64 now, float duration)
{
    FadeTicks = (__int64)(g_SalCaps.RefTimeTicksPerSec * duration);
    __int64 ticks = FadeTicks;
    float length = (float)ticks;
    if (length != 0.0f)
        FadeRate = -((float)log(32768.0) / length);
    else
        FadeRate = 1.0f;
    FadeEndTime = ticks + now;
}