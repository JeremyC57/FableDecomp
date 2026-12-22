// CDspOps::ScaleRamp(float* buffer, float gain, float step, unsigned int count) -- multiply a float block in place by a linearly ramped gain (gain, gain+step, ...)
// Leaf: ?ScaleSamples@CReverbFns@@UAEXPAMMMI@Z
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, table ??_7CReverbFns@@6B@: its relocation 2 is this function, and retail 0x012BF02C slot 2 holds this address.
//   Was the descriptive CDspOps::ScaleRamp; the lines below may still use that name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C740B0, 120 bytes, thiscall (this unused), ret 10h. No callees.
//   Slot 2 of 0x012BF02C (xref 0x012BF034).
// Identity: the x87 CDspOps table 0x012BF02C (landed CreateSharedOps 0x00C74360 builds it; the SIMD twin 0x012BF1F4 holds
//   CMixKernelsSSE 0x00C88A40..0x00C88D80 in the same slots). Names are the landed descriptive kernel names (libpk: no
//   PDB/RTTI); the CDspGain::Apply caller 0x00C74CE0 calls slot 4 as Scale(block, master, count).
// Shape: a counted loop over a post-incremented pointer; the running gain stays on the x87 stack (fld st(0) per sample, fstp st(0) at the end); unrolled by four.
#include "engine/CReverbFns.h"

void CReverbFns::ScaleSamples(float* buffer, float gain, float step, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        *buffer++ *= gain;
        gain += step;
    }
}