// Leaf: ?MixSourceDiscreteMultichannelFade@CSalBaseReverb@@QAEXPBFIGF@Z
// Flags: /GS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
// Retail-asm: 0x00C6AA53 pmulhw and 0x00C6AB43 pmulhw belong to the two original MMX helpers.
// SalSwReverb.obj identifies both file-static kernel names. Retail uses a /GS stack cookie.
#define FABLE_RETAIL_CODA_HOST_ALLOCATION_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOpenALReverb.h"
#include "libpk/MixKernelsSIMD.h"

#ifdef _MSC_VER
#define SAL_MIX_ALIGN16 __declspec(align(16))
#else
#define SAL_MIX_ALIGN16
#endif

static void FABLE_CDECL mmxMixUnaligned(const short* src, unsigned int count,
                                                        int* dst, unsigned short volume)
{
    SAL_MIX_ALIGN16 unsigned short gains[4];
    gains[0] = volume;
    gains[1] = volume;
    gains[2] = volume;
    gains[3] = volume;
    LIBPK_MMX_SCALE_ACCUMULATE16(count, src, dst, gains);
}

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

void CSalBaseReverb::MixSourceMono(const short* samples, unsigned short volume)
{
    if (volume) {
        m_bInputValid = true;
        mmxMixUnaligned(samples, 16, m_pMixBuffer, volume);
    }
}

void CSalBaseReverb::MixSourceMonoFade(const short* samples, unsigned short volume, short step)
{
    m_bInputValid = true;
    mmxMixFadeUnaligned(samples, 16, m_pMixBuffer, volume, step);
}

void CSalBaseReverb::MixSourceDiscreteMultichannel(const short* source, unsigned channels, unsigned short volume)
{
    unsigned short channelGain = static_cast<unsigned short>(volume / channels);
    if (channelGain == 0)
        return;
    m_bInputValid = true;
    for (unsigned i = 0; i < channels; ++i) {
        mmxMixUnaligned(source, 16, m_pMixBuffer, channelGain);
        source += 128;
    }
}

void CSalBaseReverb::MixSourceDiscreteMultichannelFade(const short* source, unsigned channels, unsigned short volume, short step)
{
    unsigned short channelGain = static_cast<unsigned short>(volume / channels);
    short channelStep = static_cast<short>(step / channels);
    m_bInputValid = true;
    for (unsigned i = 0; i < channels; ++i) {
        mmxMixFadeUnaligned(source + i * 128, 16, m_pMixBuffer, channelGain, channelStep);
    }
}
