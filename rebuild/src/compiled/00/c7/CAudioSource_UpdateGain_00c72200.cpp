// CAudioSource::UpdateGain(const CFadeParams* fade, bool restart, __int64 now) -- step the source's gain envelope (wait, linear attack, hold, exponential decay to the sustain level, sustain, exponential release) for the current audio time, rescheduling the next transition; once the gain falls below 1/32768 it is zeroed and Flags takes ~0x20 | 0x40, then the closing state store (Flags & ~0x5e) | state clears 0x40 again (case 0x20 is unreachable through Flags & 0x5e); true when the gain changed
// Leaf: ?UpdateGain@CAudioSource@@QAE_NPBUCFadeParams@@_N_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72200, length 741 bytes incl. the switch tables at 0x00C724A8 (dword) / 0x00C724C4 (byte); ret 10h.
//   The catalog length 770 over-captures the 0x00C724F0 getter (extent.py: 741).
// Callees: CAudioSource::StartLinearFade 0x00C72130 (x2), CAudioSource::StartExponentialFade 0x00C720C0 (x4), exp(float) 0x00C595E0
//   (?exp@@YAMM@Z, the float overload called out of line in the decay case), __ftol2 0x00BFEA70; the release case's exp and both log
//   calls are the /Oi x87 intrinsics. Global g_SalCaps.RefTimeTicksPerSec 0x0139CA20 (__int64).
// Name: descriptive (libpk/GameCODA OpenAL source, no PDB class): UpdateGain + CFadeParams are the landed caller
//   CAudioSource::ApplySound 0x00C72E00's binding (one address, one name); the HINTS label UpdateGainState is not used.
// Layout (descriptive): the landed CAudioSource model of StartLinearFade 0x00C72130 (Flags +0x28, FadeGain +0x30, FadeRate +0x34,
//   FadeEndTime +0x68, FadeTicks +0x70); CFadeParams keeps the landed Time +0x00 / Target +0x14 and adds AttackTime +0x04,
//   HoldTime +0x08, DecayTime +0x0C, SustainLevel +0x10 (types from the retail loads: pushed as dwords to the float-duration
//   callees, fmul / fadd / fld as float).
// Shape: switch on Flags & 0x5e through a two-level jump table; one `return changed` for both paths (the null-fade restart sets
//   changed = true instead of returning): retail's entry `xor al,al` keeps changed in al so the no-restart null path returns
//   it without a reload, and the Flags store follows the final load of changed.
#include <math.h>
#pragma intrinsic(log, exp)
#include "engine/CodaCaps.h"   // g_SalCaps 0x0139C988 (RefTimeTicksPerSec 0x0139CA20)
struct CFadeParams {
    float          Time;                                 // +0x00 release time (seconds)
    float          AttackTime;                           // +0x04
    float          HoldTime;                             // +0x08
    float          DecayTime;                            // +0x0c
    float          SustainLevel;                         // +0x10
    float          Target;                               // +0x14
};
struct CAudioSource {
    unsigned char  _pad00[0x28];
    unsigned long  Flags;                                // +0x28
    unsigned char  _pad2c[4];
    float          FadeGain;                             // +0x30
    float          FadeRate;                             // +0x34
    unsigned char  _pad38[0x30];
    __int64        FadeEndTime;                          // +0x68
    __int64        FadeTicks;                            // +0x70
    void StartExponentialFade(__int64 now, float duration);   // 0x00C720C0
    void StartLinearFade(__int64 now, float duration);        // 0x00C72130
    bool UpdateGain(const CFadeParams* fade, bool restart, __int64 now);
};
float __cdecl exp(float x);                              // ?exp@@YAMM@Z 0x00C595E0

bool CAudioSource::UpdateGain(const CFadeParams* fade, bool restart, __int64 now)
{
    bool changed = false;
    if (fade == 0) {
        if (restart) {
            FadeGain = 1.0f;
            changed = true;
        }
    } else {
    unsigned long state = Flags & 0x5e;
    switch (state) {
    case 0:
        if (now < FadeEndTime)
            break;
        state = 2;
        StartLinearFade(now, fade->AttackTime);
    case 2:
        if (restart)
            StartLinearFade(now, fade->AttackTime);
        if (now >= FadeEndTime) {
            FadeGain = 1.0f;
            FadeEndTime = now + (__int64)(g_SalCaps.RefTimeTicksPerSec * fade->HoldTime);
            state = 4;
        } else {
            FadeGain = 1.0f - (FadeEndTime - now) * FadeRate;
        }
        changed = true;
        break;
    case 4:
        if (now < FadeEndTime)
            break;
        StartExponentialFade(now, fade->DecayTime);
        state = 8;
    case 8:
        if (restart) {
            StartExponentialFade(now, fade->Time);
            FadeEndTime = now + (__int64)((FadeTicks - log(FadeGain)) / FadeRate);
        }
        if (fade->SustainLevel + 3.0517578e-05f > FadeGain) {
            FadeGain = fade->SustainLevel;
            state = 0x10;
        } else {
            FadeGain = exp((FadeTicks - FadeEndTime + now) * FadeRate);
        }
        changed = true;
        break;
    case 0x10:
        if (restart) {
            if (FadeGain != fade->SustainLevel) {
                FadeGain = fade->SustainLevel;
                changed = true;
            }
        }
    case 0x20:
        if (restart) {
            StartExponentialFade(now, fade->Time);
            FadeEndTime = now + (__int64)((FadeTicks - log(FadeGain)) / FadeRate);
        }
        if (FadeGain < 3.0517578e-05f) {
            FadeGain = 0.0f;
            Flags = (Flags & ~0x20) | 0x40;
        } else {
            FadeGain = (float)exp((double)((FadeTicks - FadeEndTime + now) * FadeRate));
        }
        break;
    }
    Flags = (Flags & ~0x5e) | state;
    }
    return changed;
}