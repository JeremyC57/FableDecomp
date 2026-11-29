// salFrameFloatToIntInplace(float* block) -- libpk / GameCODA 2.10 SalFrame.cpp: round a block of 128 floats to 32-bit integers in place, with SSE2 (cvtps2dq, 8 x 4 per loop) or SSE+MMX (cvtps2pi, 16 x 2 x 4, then emms) under a forced round-to-nearest MXCSR (saved and restored), else the scalar FtoL loop; detects the CPU first when that has not been done
// Leaf: _salFrameFloatToIntInplace
// Retail-asm: 0x00C6B4AB..0x00C6B522 `stmxcsr [ebp-4] .. ldmxcsr [ebp-4] ; and edx,6000h ; mov ecx,8 ; mov eax,[ebp+8] ; jmp ; cvtps2dq xmm0,[eax] .. cvtps2dq xmm3,[eax+30h] ; movdqa [eax],xmm0 .. movdqa [eax+30h],xmm3 ; add eax,40h ; dec ecx ; jne ; stmxcsr .. or ecx,edx .. ldmxcsr` and 0x00C6B52F..0x00C6B598 the same frame around `cvtps2pi mm0,[eax] .. cvtps2pi mm3,[eax+18h] ; movq [eax],mm0 .. movq [eax+18h],mm3 ; add eax,20h ; dec ecx ; jne ; emms` -- two hand SIMD rounding loops with `align 16` loop heads (the jmp-over `lea esp,[esp]` filler) inside an MXCSR rounding-mode save / round-to-nearest / restore through the one frame local; VC7.1 C++ has no stmxcsr/ldmxcsr/cvtps2dq/movdqa/cvtps2pi/movq-mm/emms form, and the xmmintrin/emmintrin intrinsic spellings allocate their own registers and temporaries (rasm1 probe of the landed twin 0x00C6B3A0). The CPU-flag tests, the detection call and the scalar fallback loop are C++.
// Helper (2026-11-05 asm migration): the retail inline-asm blocks are the shared libpk/FtoL.h and the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, families FISTP, SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B490, 307 bytes, __cdecl, plain `ret` (three epilogues), ebp frame with one local
//   (the MXCSR word at [ebp-4]). Globals: the CPU-detected flag 0x0143BC78, SSE2 flag 0x0143BC7D, SSE flag 0x0143BC7C;
//   callees: the CPU detection 0x00C52E40, FtoL 0x00C6B240.
// Identity: the float-to-int counterpart of the landed retail_asm twins ConvertInt128BlockToFloat 0x00C6B3A0 /
//   ConvertInt128BlockToFloatInPlace_00c6b5d0 (same flags, same detection call, same loop frames; this one converts the
//   other way and switches the MXCSR rounding mode to nearest around the SSE loops). No caller references it directly
//   (a function-pointer table entry, like its siblings). Name: the GameCODA 2.10 SDK (one source; libpk has no PDB): CODAApi.lib and
//   CODAApiDbg.lib member SalFrame.obj define the C symbol _salFrameFloatToIntInplace beside _salFrameFloatToInt (0x00C6B260, this
//   TU). Was the descriptive ConvertFloat128BlockToIntInPlace (the manifest's "FloatArrayRound_CPU" was descriptive too).
// Shape: FtoL's body (the landed retail_asm 0x00C6B240) sits in this TU, so VC7.1 knows it leaves edx alone and keeps the
//   loop index in edx across the call (`xor edx,edx ... call ; mov [esi+edx*4],eax ; inc edx ; cmp edx,80h ; jb`); the
//   unsigned index gives retail's `jb`. `optimize("y", off)` keeps the ebp frame (as in the twins).
#define FABLE_LIBPK_FTOL_MACRO_ONLY   // this TU defines the C symbol _FtoL itself (0x00C6B240)
#include "libpk/FtoL.h"
#include "libpk/MixKernelsSIMD.h"
#include "libpk/SalFrameFloatToInt.h"
#ifndef FABLE_PORTABLE
#include <xmmintrin.h>                                     // _MM_GET / _MM_SET_ROUNDING_MODE (stmxcsr / ldmxcsr)
#endif
extern bool g_cpuDetected;                                  // 0x0143BC78
extern bool g_cpuHasSSE;                                    // 0x0143BC7C
extern bool g_cpuHasSSE2;                                   // 0x0143BC7D
void __cdecl DetectCpu();                                   // 0x00C52E40
extern "C" long __cdecl FtoL(float f)                       // 0x00C6B240 (same TU)
{
    long result;
    LIBPK_FTOL(result, f);
    return result;
}
#pragma optimize("y", off)
// salFrameFloatToInt (0x00C6B260, the Option S thin row global_salFrameFloatToInt_00c6b260.cpp; GameCODA 2.10 SalFrame.cpp, the
// SDK's own C symbol _salFrameFloatToInt): pfSource's 128 floats rounded to nearest 32-bit integers in pDest, by the SSE2 or SSE+MMX
// kernel of libpk/SalFrameFloatToInt.h (forced round-to-nearest MXCSR, saved and restored) or the scalar FtoL loop; detects the
// CPU first when that has not been done. Retail order in this TU: FtoL 0x00C6B240, this 0x00C6B260, ..., 0x00C6B490 below.
extern "C" void __cdecl salFrameFloatToInt(int* pDest, const float* pfSource)
{
    if (!g_cpuDetected)
        DetectCpu();
    if (g_cpuHasSSE2) {
#ifndef FABLE_PORTABLE
        unsigned int rounding = _MM_GET_ROUNDING_MODE();
        _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
#endif
        LIBPK_SSE2_CONVERT_FLOAT128_TO_INT(pfSource, pDest);
#ifndef FABLE_PORTABLE
        _MM_SET_ROUNDING_MODE(rounding);
#endif
    } else if (g_cpuHasSSE) {
#ifndef FABLE_PORTABLE
        unsigned int rounding = _MM_GET_ROUNDING_MODE();
        _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
#endif
        LIBPK_SSE_CONVERT_FLOAT128_TO_INT(pfSource, pDest);
#ifndef FABLE_PORTABLE
        _MM_SET_ROUNDING_MODE(rounding);
#endif
    } else {
        for (unsigned long i = 0; i < 128; ++i)
            pDest[i] = FtoL(pfSource[i]);
    }
}
extern "C" void __cdecl salFrameFloatToIntInplace(float* block)
{
    unsigned long csr;
    if (!g_cpuDetected)
        DetectCpu();
    if (g_cpuHasSSE2) {
        LIBPK_SSE2_CONVERT_FLOAT128_TO_INT_IN_PLACE(csr, block);
    } else if (g_cpuHasSSE) {
        LIBPK_SSE_CONVERT_FLOAT128_TO_INT_IN_PLACE(csr, block);
    } else {
        for (unsigned long i = 0; i < 128; ++i)
            ((long*)block)[i] = FtoL(block[i]);
    }
}
// Naming (NF495, 2026-11-29): self ?ConvertFloat128BlockToIntInPlace@@YAXPAM@Z (registered descriptive) -> _salFrameFloatToIntInplace (extern "C"): the GameCODA 2.10 SDK names it (CODAApi.lib / CODAApiDbg.lib member SalFrame.obj, COFF symbol table; one source, registered one-source:gamecoda-sdk). Option S owner: the thin row 0x00C6B260 includes this file unchanged.
