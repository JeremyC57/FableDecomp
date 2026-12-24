// CCodaSource::SetLevel(int iLevel) -- set the level in hundredths of a decibel and its linear gain
// Leaf: ?SetLevel@CCodaSource@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42FB0, 36 bytes, thiscall `ret 4`. Only caller: the C API wrapper at 0x00C35AC0 (call at 0x00C35AC9, no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 36 bytes in the SDK too; it calls sal_levelToGain where Fable.exe calls 0x00C42C90.
// Callee: 0x00C42C90, landed under a descriptive name because the SDK name sal_levelToGain belongs to the copy 0x00C54AE0.
// Shape: retail keeps `this` in ecx across the call. VC7.1 does that when the callee's body stands earlier in the same unit, so this file holds the landed body of 0x00C42C90 as well.
// Retail-asm: 0x00C42CC5..0x00C42CF4 `fld [esp+4] ; fmul [esp] ; frndint ; fst [esp+8] ; wait ; fld1 ; fscale ; fxch st(1) ; fstp [esp+10h] ; fld [esp+4] ; fmul [esp] ; fsub [esp+8] ; f2xm1 ; fadd [esp+18h] ; fmulp st(1),st ; fstp [esp+0Ch] ; wait` -- libpk's inline-assembly 2^x block (the landed retail_asm twin MillibelsToAmplitude_00c40ee0 0x00C40EE0, byte-identical); frndint, fscale and f2xm1 have no VC7.1 intrinsic form and the `wait`s are asm-only; the prologue test, the exponent and the two constants are C++.
// Helper (2026-11-05 asm migration): the 17-instruction x87 2^x block is the shared libpk/Pow10.h (LIBPK_POW10_BLOCK; byte-matching
//   path + FABLE_PORTABLE twin); the row has no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family POW10.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#include "libpk/Pow10.h"

float __cdecl MillibelsToAmplitude_00c42c90(long millibels)
{
    if (millibels <= -10000)
        return 0.0f;
    float scale;
    float result;
    float whole;
    float log2of10 = 3.32192802f;                  // 0x40549A78
    float exponent = millibels * 0.0005f;
    float one = 1.0f;
    LIBPK_POW10_BLOCK(log2of10, exponent, whole, scale, one, result);
    return result;
}

void CCodaSource::SetLevel(int iLevel)
{
    if (m_Params.iLevel != iLevel) {
        m_Params.iLevel = iLevel;
        m_Params.fGain = MillibelsToAmplitude_00c42c90(iLevel);
        m_Params.ffUpdate |= 2;
    }
}
