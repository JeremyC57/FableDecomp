// CSalOpenALReverb::GetFrame(short* output) -- copy the 128-sample 32-bit mix block of the base into the 16-bit output, saturating each sample to the short range
// Leaf: ?GetFrame@CSalOpenALReverb@@UAEXPAF@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C71750, length 203 bytes (+ int3 padding), `ret 4`. Slot 7, the last, of the vftable 0x012BEDF4, its only
//   reference; the base table 0x012B95C4 holds the empty CSalBaseReverb body 0x00C540F0 there.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenALReverb.obj: the last slot of this class's table, after Process. By position: the later SDK body copies 128 longs unclamped.
// Layout: engine/CSalOpenALReverb.h; the base constructor 0x00C6AD70 aims m_pMixBuffer (+0x21C) at the 16-byte-aligned mix block inside the object (this+0x1b & ~15).
// Shape: the source loop is hand-unrolled by four with an unsigned counter (`cmp eax,200h ; jb`: the counter becomes
//   the byte offset, the output a pointer stepped by 8); every element re-reads the +0x21c member because the short
//   stores may alias it; the saturation is an inline copy of the out-of-line LTCG helper 0x00C716E0.
#include "engine/CSalOpenALReverb.h"

inline short ClampSample(long value)
{
    if (value > 0x7fff)
        return 0x7fff;
    if (value < -0x8000)
        return -0x8000;
    return (short)value;
}

void CSalOpenALReverb::GetFrame(short* output)
{
    for (unsigned long i = 0; i < 128; i += 4) {
        output[i + 0] = ClampSample(m_pMixBuffer[i + 0]);
        output[i + 1] = ClampSample(m_pMixBuffer[i + 1]);
        output[i + 2] = ClampSample(m_pMixBuffer[i + 2]);
        output[i + 3] = ClampSample(m_pMixBuffer[i + 3]);
    }
}
