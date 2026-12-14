// mmxMixUnaligned(const unsigned char* source, long quadCount, long* accumulator, unsigned short volume) -- libpk mixer (MMX path): accumulate `count` blocks of eight 16-bit samples into the 32-bit mix buffer, each sample scaled by a Q15 gain (pmulhw, sign-extended, >> 15), two quadwords per iteration
// Retail-asm: 0x00C6AA3C..0x00C6AAAC `mov ecx,[ebx+0Ch] ; mov eax,[ebx+8] ; mov edx,[ebx+10h] ; movq mm7,[ebp-20h] ; movq mm0,[eax] ; pmulhw mm0,mm7 ; pxor mm1,mm1 ; pxor mm2,mm2 ; punpcklwd mm1,mm0 ; punpckhwd mm2,mm0 ; psrad mm1,0Fh ; psrad mm2,0Fh ; paddd mm1,[edx] ; paddd mm2,[edx+8] ; movq [edx],mm1 ; movq [edx+8],mm2 ; movq mm3,[eax+8] .. movq [edx+18h],mm5 ; add eax,10h ; add edx,20h ; dec ecx ; jne ; emms` -- the hand MMX kernel of the landed retail_asm twin ScaleAccumulate16MMX 0x00C6F0F0 (byte-identical; `align 16` on the loop head); mmintrin gives a different register allocation. The four word stores that fill the gain vector, the /GS cookie and the 16-byte frame alignment are C++ (an `__declspec(align(16))` local under /GS).
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1, /GS) @ 0x00c6aa10, 173 bytes, __cdecl, plain `ret`; arguments read through ebx (the saved
//   caller esp) because esp is realigned for the local. Cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9.
// Identity (descriptive): bound ?mmxMixUnaligned@@YAXPBEJPAJG@Z by the landed CSoundMixer::MixBlocks 0x00C6ACC0, whose (source, count, accumulator, volume) order is the body's (eax is read, edx accumulated); the landed CSampleScaler_00c6ac60::Scale 0x00C6AC60 binds it as ?ScaleSamplesByPackedVolume@@YAXPAXJPBXG@Z with destination and source swapped -- a label correction.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c6aa10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?mmxMixUnaligned@@YAXPBFIPAHG@Z
// Descriptive: mmxMixUnaligned: name from the GameCODA 2.10 SDK (CODAApi.lib,CODAApiDbg.lib,OpenAL32.lib,OpenAL32Dbg.lib); no Fable PDB has it (one source).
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

void FABLE_CDECL mmxMixUnaligned(const short* src, unsigned int count,
                                                        int* dst, unsigned short volume)
{
    SAL_MIX_ALIGN16 unsigned short gains[4];
    gains[0] = volume;
    gains[1] = volume;
    gains[2] = volume;
    gains[3] = volume;
    LIBPK_MMX_SCALE_ACCUMULATE16(count, src, dst, gains);
}
