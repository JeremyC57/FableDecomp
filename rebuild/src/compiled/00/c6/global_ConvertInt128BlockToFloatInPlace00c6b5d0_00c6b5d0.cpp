// salFrameIntToFloatInplace(float* block) -- libpk / GameCODA 2.10 SalFrame.cpp: convert a block of 128 32-bit integers to floats in place, with SSE2 (cvtdq2ps, 8 x 4 per loop), else SSE+MMX (cvtpi2ps, 16 x 4, then emms), else the x87 fild/fstp loop; detects the CPU first when that has not been done
// Leaf: _salFrameIntToFloatInplace
// Retail-asm: 0x00C6B5EA..0x00C6B622 `mov ecx,8 ; mov eax,[ebp+8] ; jmp ; cvtdq2ps xmm0,[eax] .. cvtdq2ps xmm3,[eax+30h] ; movaps [eax],xmm0 .. movaps [eax+30h],xmm3 ; add eax,40h ; dec ecx ; jne` and 0x00C6B62F..0x00C6B664 `mov ecx,10h ; mov eax,[ebp+8] ; jmp ; cvtpi2ps xmm0,[eax] .. cvtpi2ps xmm3,[eax+18h] ; movlps [eax],xmm0 .. movlps [eax+18h],xmm3 ; add eax,20h ; dec ecx ; jne ; emms` -- two hand SIMD conversion loops with `align 16` loop heads (the jmp-over filler), the in-place twin of the landed retail_asm ConvertInt128BlockToFloat 0x00C6B3A0 (same CPU flags, same detection call, same loops with one pointer); VC7.1 cannot emit cvtdq2ps/cvtpi2ps/movaps/movlps/emms from plain C++ and the intrinsic spellings allocate registers differently (rasm1 probe of the twin). The CPU-flag tests, the detection call and the scalar x87 fallback loop are C++.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B5D0, 219 bytes, __cdecl, plain `ret`, ebp frame (the asm blocks). Globals: the
//   CPU-detected flag 0x0143BC78, SSE2 flag 0x0143BC7D, SSE flag 0x0143BC7C; callee: the CPU detection 0x00C52E40.
// Name: the GameCODA 2.10 SDK (one source; libpk has no PDB): CODAApi.lib and CODAApiDbg.lib member SalFrame.obj define the C
//   symbol _salFrameIntToFloatInplace (was the descriptive ConvertInt128BlockToFloatInPlace_00c6b5d0, after the landed twin). The catalog's "Math_ConvertFloatsToIntegers" has the direction backwards, and the landed
//   caller CDecodedStream::PumpBlock 0x00C546E0 declares this address as `ResetDecoder(void*)` -- both are invented; the body only
//   converts its block in place (the caller passes the decoder's 128-sample block at +0x21C).
#include "libpk/MixKernelsSIMD.h"
extern bool g_cpuDetected;                                  // 0x0143BC78
extern bool g_cpuHasSSE;                                    // 0x0143BC7C
extern bool g_cpuHasSSE2;                                   // 0x0143BC7D
void __cdecl DetectCpu();                                   // 0x00C52E40
#pragma optimize("y", off)
extern "C" void __cdecl salFrameIntToFloatInplace(float* block)
{
    if (!g_cpuDetected)
        DetectCpu();
    if (g_cpuHasSSE2) {
        LIBPK_SSE2_CONVERT_INT128_TO_FLOAT_IN_PLACE(block);
    } else if (g_cpuHasSSE) {
        LIBPK_SSE_CONVERT_INT128_TO_FLOAT_IN_PLACE(block);
    } else {
        for (long i = 0; i < 128; ++i)          // the compiler unrolls it eight times (16 iterations in ecx)
            block[i] = (float)((long*)block)[i];
    }
}
// Naming (NF496, 2026-11-29): self ?ConvertInt128BlockToFloatInPlace_00c6b5d0@@YAXPAM@Z (descriptive) -> _salFrameIntToFloatInplace (extern "C"): the GameCODA 2.10 SDK names it (SalFrame.obj; release COMDAT 219 bytes = retail, fourth of the four); one source, registered one-source:gamecoda-sdk. Its landed caller 0x00C546E0 respells its call in the same batch.
