// CDspOps::Add(float* dst, const float* src, unsigned int count) -- add a source float block into the destination block
// Leaf: ?AddSamples@CReverbFns@@UAEXPAMPBMI@Z
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, table ??_7CReverbFns@@6B@: its relocation 5 is this function, and retail 0x012BF02C slot 5 holds this address.
//   Was the descriptive CDspOps::Add; the lines below may still use that name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C741C0, 107 bytes, thiscall (this unused), ret 0Ch. No callees.
//   Slot 5 of 0x012BF02C (xref 0x012BF040).
// Identity: the x87 CDspOps table 0x012BF02C (landed CreateSharedOps 0x00C74360 builds it; the SIMD twin 0x012BF1F4 holds
//   CMixKernelsSSE 0x00C88A40..0x00C88D80 in the same slots). Names are the landed descriptive kernel names (libpk: no
//   PDB/RTTI); the CDspGain::Apply caller 0x00C74CE0 calls slot 4 as Scale(block, master, count).
// Shape: a counted loop over post-incremented pointers (indexing gives a [base+i*4] walk); VC7.1 /O2 unrolls it by four (count>=4 block, then the remainder loop).
#include "engine/CReverbFns.h"

void CReverbFns::AddSamples(float* dst, const float* src, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
        *dst++ += *src++;
}