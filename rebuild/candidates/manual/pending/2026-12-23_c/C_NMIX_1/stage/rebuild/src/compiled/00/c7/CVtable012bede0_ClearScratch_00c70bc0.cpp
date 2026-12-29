// CSalRenderHrtfSSE2::ClearFilterHistory() -- zeroes the 64 samples of history in front of the audio buffer
// Leaf: ?ClearFilterHistory@CSalRenderHrtfSSE2@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70BC0, 66 bytes, slot 1 of the class table 0x012BEDE0.
// Name: the class table: slot 1 of 0x012BEDE0 is ClearFilterHistory in CSalRender (GameCODA 2.10 SDK); the clear of 128 bytes is in line here, the SDK calls mmxMemclear192. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C701E0.
// Callees: none.
// Retail-asm: 0x00C70BD5..0x00C70BFA `xorps xmm0,xmm0 ; movdqa xmmword ptr [edi],xmm0 .. movdqa [edi+70h],xmm0` -- a hand SSE2 store block on a fixed edi loaded from a frame local (`mov [esp+4],eax ; mov edi,[esp+4]`): VC7.1 RTM has no intrinsic that names edi or keeps the pointer in a frame slot; the MMX twin of the same slot is 0x00C701E0 and the libpk SIMD kernels are hand asm (landed 0x00C5D4B0 / 0x00C6D370). The pointer arithmetic, the local and the frame are C++.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfSSE2.h"
#include "libpk/MixKernelsSIMD.h"
void CSalRenderHrtfSSE2::ClearFilterHistory()
{
    short* pHistory = m_pAudio - 64;
    LIBPK_SSE_ZERO128(pHistory);
}
