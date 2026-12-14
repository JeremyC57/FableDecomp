// Leaf: ?MixSourceMonoFade@CSalBaseReverb@@QAEXPBFGF@Z
// Flags: /O2 /Oy /W3 /GS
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

void CSalBaseReverb::MixSourceMonoFade(const short* samples, unsigned short volume, short step)
{
    m_bInputValid = true;
    mmxMixFadeUnaligned(samples, 16, m_pMixBuffer, volume, step);
}
