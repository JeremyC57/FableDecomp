// Leaf: ?mmxMix@SalRenderPanMMX@@YAXPBFKPAJF@Z
// PLAN5: Caller 00c6f990 selects the SalRenderPanMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained.
// ScaleAccumulate16MMX_00c6f730(const short* src, unsigned long count, long* dst, short gain) -- libpk mixer (MMX path): accumulate `count` blocks of eight 16-bit samples into the 32-bit mix buffer, each sample scaled by a Q15 gain (pmulhw, sign-extended, >> 15), two quadwords per iteration
// Retail-asm: 0x00C6F75C..0x00C6F7CC `mov ecx,[ebx+0Ch] ; mov eax,[ebx+8] ; mov edx,[ebx+10h] ; movq mm7,[ebp-20h] ; movq mm0,[eax] ; pmulhw mm0,mm7 ; pxor mm1,mm1 ; pxor mm2,mm2 ; punpcklwd mm1,mm0 ; punpckhwd mm2,mm0 ; psrad mm1,0Fh ; psrad mm2,0Fh ; paddd mm1,[edx] ; paddd mm2,[edx+8] ; movq [edx],mm1 ; movq [edx+8],mm2 ; movq mm3,[eax+8] .. movq [edx+18h],mm5 ; add eax,10h ; add edx,20h ; dec ecx ; jne ; emms` -- the hand MMX kernel of the landed retail_asm twin ScaleAccumulate16MMX 0x00C6F0F0 (byte-identical; `align 16` on the loop head); mmintrin gives a different register allocation. The four word stores that fill the gain vector, the /GS cookie and the 16-byte frame alignment are C++ (an `__declspec(align(16))` local under /GS).
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1, /GS) @ 0x00c6f730, 173 bytes, __cdecl, plain `ret`; arguments read through ebx (the saved
//   caller esp) because esp is realigned for the local. Cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9.
// Identity (descriptive): unbound; a byte-identical copy of the landed ScaleAccumulate16MMX 0x00C6F0F0 next to its SSE twin, called by 0x00C6F800 and 0x00C6F990 (four calls).
#include "libpk/MixKernelsSIMD.h"
namespace SalRenderPanMMX {
void __cdecl mmxMix(const short* src, unsigned long count, long* dst, short gain)
{
    __declspec(align(16)) short gains[4];
    gains[0] = gain;
    gains[1] = gain;
    gains[2] = gain;
    gains[3] = gain;
    LIBPK_MMX_SCALE_ACCUMULATE16(count, src, dst, gains);
}
} // namespace SalRenderPanMMX