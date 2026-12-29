// CSalRenderHrtfMMX::ClearFilterHistory() -- zeroes the 64 samples of history in front of the audio buffer
// Leaf: ?ClearFilterHistory@CSalRenderHrtfMMX@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C701E0, 92 bytes, slot 1 of the class table 0x012BEDCC.
// Name: the class table: slot 1 of 0x012BEDCC is ClearFilterHistory in CSalRender (GameCODA 2.10 SDK); the clear of 128 bytes is in line here, the SDK calls mmxMemclear192.
// Callees: none.
// Retail-asm: 0x00C701F5..0x00C70237 `pxor mm0,mm0 ; movq qword ptr [edi],mm0 .. movq [edi+78h],mm0 ; emms` -- a hand MMX store block on a fixed edi loaded from a frame local (`mov [esp+4],eax ; mov edi,[esp+4]`): the VC7.1 RTM include set has no mmintrin.h (GOTCHAS 0xA44250); the same block as the free helper 0x00C700D0 and the landed MMX copy 0x00C70040. The pointer arithmetic, the local and the frame are C++.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfMMX.h"
#include "libpk/MixKernelsSIMD.h"
void CSalRenderHrtfMMX::ClearFilterHistory()
{
    short* pHistory = m_pAudio - 64;
    LIBPK_MMX_ZERO128(pHistory);
}
