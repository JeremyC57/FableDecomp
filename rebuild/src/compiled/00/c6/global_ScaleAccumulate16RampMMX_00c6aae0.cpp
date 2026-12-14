// mmxMixFadeUnaligned(const short* src, unsigned int count, int* dst, unsigned short volume, short step) -- libpk / GameCODA MMX mixer: scale 8 16-bit samples per pass by a 4-lane volume ramp (pmulhw; the ramp advances by 4*step after each quad, saturating) and add them, widened to 32 bits, into the accumulator
// Leaf: ?mmxMixFadeUnaligned@@YAXPBFIPAHGF@Z
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AAE0, 211 bytes, aligned /GS frame (`and esp,-16` through ebx), plain `ret`.
// Name: GameCODA 2.10 CODAApi.lib SalSwReverb.obj `?mmxMixFadeUnaligned@@YAXPBFIPAHGF@Z` (one source, the vendor SDK library: the
//   file-static MMX kernel, exact parameter types). Pass 33 kit g51 respelled the landed descriptive ScaleAccumulate16RampMMX
//   (K / PAJ / F) to it, with its same-TU caller 0x00C6AC90; body from the Codex pass 33 respell unit 00c6aae0 (read as data).
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
// Retail-asm: 0x00C6AB43 pmulhw in the ramp kernel.
// SalSwReverb.obj identifies the file-static kernel. Retail uses a /GS stack cookie.
#define FABLE_RETAIL_CODA_HOST_ALLOCATION_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOpenALReverb.h"
#include "libpk/MixKernelsSIMD.h"

#ifdef _MSC_VER
#define SAL_MIX_ALIGN16 __declspec(align(16))
#else
#define SAL_MIX_ALIGN16
#endif

static void FABLE_CDECL mmxMixFadeUnaligned(const short* src, unsigned int count,
                                                            int* dst, unsigned short volume, short step)
{
    SAL_MIX_ALIGN16 short gains[4];
    SAL_MIX_ALIGN16 short increments[4];
    gains[0] = static_cast<short>(volume);
    gains[1] = static_cast<short>(volume + step);
    gains[2] = static_cast<short>(volume + 2 * step);
    gains[3] = static_cast<short>(volume + 3 * step);
    increments[0] = static_cast<short>(4 * step);
    increments[1] = static_cast<short>(4 * step);
    increments[2] = static_cast<short>(4 * step);
    increments[3] = static_cast<short>(4 * step);
    LIBPK_MMX_SCALE_ACCUMULATE16_RAMP(count, src, dst, gains, increments);
}

// Fidelity: scaffolding, not retail. Retain the landed test entry unchanged.
// The internal kernel requires a direct same-unit call for its private ABI.
void FABLE_CDECL MixQuadsMMX_00c6aae0(const short* src,unsigned long count,long* dst,short initial,short step)
{
    mmxMixFadeUnaligned(src,count,reinterpret_cast<int*>(dst),static_cast<unsigned short>(initial),step);
}
