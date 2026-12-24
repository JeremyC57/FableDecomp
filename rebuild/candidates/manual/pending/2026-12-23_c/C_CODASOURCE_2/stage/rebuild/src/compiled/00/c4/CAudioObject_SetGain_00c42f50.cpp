// CCodaSource::SetGain(float fGain) -- set the linear gain and its level in hundredths of a decibel
// Leaf: ?SetGain@CCodaSource@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42F50, 96 bytes, thiscall `ret 4`. Only caller: the C API wrapper 0x00C35AF0.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 96 bytes in the SDK too, the same two constants.
// Shape: sal_gainToLevel is expanded, with the log10 intrinsic and the inline float to int conversion (libpk/FtoL.h); the function name follows sal_levelToGain of the SDK.
// Retail-asm: 0x00C42F8F `fld dword ptr [esp+8]` + 0x00C42F93 `fistp dword ptr [esp]` -- libpk's inline-assembly float-to-long block of sal_gainToLevel (the out-of-line copy is 0x00C40F50), expanded here as a __forceinline: the product is stored to the by-value parameter copy in the dead `fGain` slot and reloaded, the result lands in the `push ecx` word; VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline-asm.
// Helper: the block is the shared libpk/FtoL.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
#include "libpk/FtoL.h"
extern "C" double __cdecl log10(double);
#pragma intrinsic(log10)
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

FABLE_FORCEINLINE int sal_gainToLevel(float fGain)
{
    if (fGain != 0.0f) {
        int iLevel = FtoL((float)log10(fGain) * 2000.0f);
        if (iLevel >= -10000)
            return iLevel;
    }
    return -10000;
}

void CCodaSource::SetGain(float fGain)
{
    if (m_Params.fGain != fGain) {
        m_Params.fGain = fGain;
        m_Params.iLevel = sal_gainToLevel(fGain);
        m_Params.ffUpdate |= 2;
    }
}
