// CDspOps::ScaleRampCopy(float* dst, const float* src, float gain, float step, unsigned int count) -- write a source float block scaled by a linearly ramped gain (gain, gain+step, ...) into the destination block
// Leaf: ?ScaleSamples@CReverbFns@@UAEXPAMPBMMMI@Z
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, table ??_7CReverbFns@@6B@: its relocation 1 is this function, and retail 0x012BF02C slot 1 holds this address.
//   Was the descriptive CDspOps::ScaleRampCopy; the lines below may still use that name.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C74130, thiscall (this unused). No callees.
//   Slot 1 of 0x012BF02C (xref 0x012BF030).
// Identity: the x87 CDspOps table 0x012BF02C (landed CreateSharedOps 0x00C74360 builds it; the SIMD twin 0x012BF1F4 holds
//   CMixKernelsSSE 0x00C88A40..0x00C88D80 in the same slots). The slot names are the landed descriptive kernel names of the
//   CDspOps model (landed 0x00C73FC0..0x00C741C0 declare this very slot); libpk has no PDB/RTTI. Catalogued as gap-scan.
// Shape: a counted loop over post-incremented pointers (`*p++ op= x` gives retail's bumped [eax-10h].. operands); VC7.1 /O2
//   unrolls it by four (count>=4 block, then the remainder loop).
#include "engine/CReverbFns.h"

void CReverbFns::ScaleSamples(float* dst, const float* src, float gain, float step, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        *dst++ = *src++ * gain;
        gain += step;
    }
}