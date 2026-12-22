// CDspOps::ScaleCopy(float* dst, const float* src, float gain, unsigned int count) -- write a source block times a constant gain into the destination block
// Leaf: ?ScaleSamples@CReverbFns@@UAEXPAMPBMMI@Z
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, table ??_7CReverbFns@@6B@: its relocation 3 is this function, and retail 0x012BF02C slot 3 holds this address.
//   Was the descriptive CDspOps::ScaleCopy; the lines below may still use that name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C74030, 119 bytes, thiscall (this unused), ret 10h. No callees.
//   Slot 3 of 0x012BF02C (xref 0x012BF038).
// Identity: the x87 CDspOps table 0x012BF02C (landed CreateSharedOps 0x00C74360 builds it; the SIMD twin 0x012BF1F4 holds
//   CMixKernelsSSE 0x00C88A40..0x00C88D80 in the same slots). Names are the landed descriptive kernel names (libpk: no
//   PDB/RTTI); the CDspGain::Apply caller 0x00C74CE0 calls slot 4 as Scale(block, master, count).
// Shape: a counted loop over post-incremented pointers (indexing gives a [base+i*4] walk); VC7.1 /O2 unrolls it by four (count>=4 block, then the remainder loop).
#include "engine/CReverbFns.h"

void CReverbFns::ScaleSamples(float* dst, const float* src, float gain, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
        *dst++ = *src++ * gain;
}