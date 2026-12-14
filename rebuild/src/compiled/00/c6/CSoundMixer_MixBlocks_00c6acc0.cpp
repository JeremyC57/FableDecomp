// CSalBaseReverb::MixSourceDiscreteMultichannel(const unsigned char* blocks, unsigned long blockCount, unsigned short totalVolume) -- splits the volume evenly over the blocks and accumulates each 0x100-byte block of samples into the mixer's accumulator
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C6ACC0, length 73 bytes (+ int3 padding).
// Callee: mmxMixUnaligned 0x00C6AA10 (__cdecl; MMX `pmulhw` scale of 16 sample quads by the volume
//         word, added into the 32-bit accumulator: (source, count, accumulator, volume)).
// Catalog label "CTCHeroStats::ApplyVectorScale" is a Ghidra guess in the no-RTTI 0x00C6xxxx module.
// The object is the software mixer reached through the global sound system (0x0143BC2C -> +0x17c,
// caller 0x00C5C8FF passes the channel's 16-bit volume from +0x24a); no class name survives, so the
// class is named after its job. Layout: +0x08 a "something was mixed" byte, +0x21c the accumulator.
// Shape: `div` of the zero-extended 16-bit total by the unsigned block count, the quotient kept in
// ebx and tested as a word (`test bx,bx`); the early return precedes the flag store; the loop counts
// the block count down in ebp (`dec ebp ; jne`) with the source pointer stepping 0x100 bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c6acc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
