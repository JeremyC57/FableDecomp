// CSalMixerLimiterSSE2::MixFrame -- adds 128 samples of 32 bits with SSE2 (the object is not used)
// Leaf: ?MixFrame@CSalMixerLimiterSSE2@@UAEXPBHPAH@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterSSE2); the class table 0x012B5DE0 holds this function in slot 5.
// Naming (kit C_SALTABS_1): the self was ?AddInt128Block_00c5d4b0@@YGXPBJPAJ@Z.
// Retail-asm: 0x00C5D4B3..0x00C5D500 `mov ecx,8 ; mov eax,[ebp+8] ; mov edx,[ebp+0Ch] ; movdqa xmm0,[eax] .. movdqa xmm3,[eax+30h] ; paddd xmm0,[edx] .. paddd xmm3,[edx+30h] ; movdqa [edx],xmm0 .. movdqa [edx+30h],xmm3 ; add eax,40h ; add edx,40h ; dec ecx ; jne` -- a hand SSE2 accumulate loop (19 instructions, the loop jne, an `align 16` on the loop head: rasm1 family (f)): fixed eax/edx/ecx, memory-operand paddd, no spill; the emmintrin spelling (rasm1 probe) allocates registers and the loop counter differently and gives no bare `push ebp ; mov ebp,esp` frame without locals. The whole function is the block; the frame is compiler-emitted.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D4B0, 86 bytes, __stdcall (`ret 8`); referenced from the kernel table at 0x012B5DF4.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/MixKernelsSIMD.h"

void CSalMixerLimiterSSE2::MixFrame(const int* pInput, int* pOutput)
{
    LIBPK_SSE2_ADD_INT128_BLOCK(pInput, pOutput);
}
