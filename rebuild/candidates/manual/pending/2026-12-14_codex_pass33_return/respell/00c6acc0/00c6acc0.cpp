// Leaf: ?MixSourceDiscreteMultichannel@CSalBaseReverb@@QAEXPBFIG@Z
// Flags: /O2 /Oy /W3 /GS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
// Retail-asm: 0x00C6AA53 pmulhw in the constant-gain kernel.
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

// Descriptive: integer division before narrowing applies both to the initial
// gain and to the signed ramp. The channel count is unsigned in both divisions.
static inline unsigned int PerChannel(unsigned value,unsigned channels)
{
    return value / channels;
}

void CSalBaseReverb::MixSourceDiscreteMultichannel(const short* source, unsigned channels, unsigned short volume)
{
    unsigned short channelGain = static_cast<unsigned short>(PerChannel(volume, channels));
    if (channelGain == 0)
        return;
    m_bInputValid = true;
    for (unsigned i = 0; i < channels; ++i) {
        mmxMixUnaligned(source, 16, m_pMixBuffer, channelGain);
        source += 128;
    }
}
