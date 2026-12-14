// CSalBaseReverb::MixSourceDiscreteMultichannelFade(const short* source, unsigned channels, unsigned short volume, short step) -- mark the reverb input valid and mix each channel's 128-sample block into the reverb mix buffer through this TU's MMX ramp kernel, the volume and its ramp step divided by the channel count
// Leaf: ?MixSourceDiscreteMultichannelFade@CSalBaseReverb@@QAEXPBFIGF@Z
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AD10, 89 bytes; calls its same-TU kernel copy mmxMixFadeUnaligned 0x00C6AAE0 (GameCODA SalSwReverb.obj
//   name, respelled in pass 33 kit g51). Codex pass 33 row (text read as data).
// Name: descriptive (one-source:gamecoda-sdk): GameCODA 2.10 SalSwReverb.obj names the operation MixSourceDiscreteMultichannelFade (a virtual of
//   CSalSwReverb / CSalOpenALReverb there); retail calls it directly on the +0x17C platform reverb, typed CSalBaseReverb by the SDK's
//   CSalPlatform::GetReverb. The landed siblings 0x00C6AC90 / 0x00C6ACC0 still carry the older descriptive class CSoundMixer.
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

// Inferred: the shared quotient expands at both call sites. The aligned kernel
// otherwise leaves EBX unavailable in the allocator for the next function.
// Descriptive: integer division before narrowing applies both to the initial
// gain and to the signed ramp. The channel count is unsigned in both divisions.
static inline unsigned int PerChannel(unsigned value,unsigned channels)
{
    return value / channels;
}

void CSalBaseReverb::MixSourceDiscreteMultichannelFade(const short* source, unsigned channels, unsigned short volume, short step)
{
    unsigned short channelGain = static_cast<unsigned short>(PerChannel(volume, channels));
    short channelStep = static_cast<short>(PerChannel(step, channels));
    m_bInputValid = true;
    for (unsigned i = 0; i < channels; ++i) {
        mmxMixFadeUnaligned(source + i * 128, 16, m_pMixBuffer, channelGain, channelStep);
    }
}
