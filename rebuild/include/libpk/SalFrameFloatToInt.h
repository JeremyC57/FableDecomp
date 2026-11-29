// SalFrameFloatToInt.h -- libpk / GameCODA 2.10 SalFrame.cpp: the two hand-written SIMD loops of salFrameFloatToInt
// (0x00C6B260), the copying counterpart of libpk/MixKernelsSIMD.h's CONVERT_FLOAT128_TO_INT_IN_PLACE loops (0x00C6B490): 128 floats
// of one aligned block converted to 32-bit integers in another under the current MXCSR rounding. The caller forces round-to-nearest
// around them in C++ (_MM_GET_ROUNDING_MODE / _MM_SET_ROUNDING_MODE: retail's stmxcsr / ldmxcsr frame picks its registers per path,
// eax in the SSE2 path and edx in the SSE path, as compiled code does). Isolated as macros like their MixKernelsSIMD.h siblings;
// the macro names the function's own parameters directly (an asm operand that names a C variable reads its frame slot).
//   LIBPK_SSE2_CONVERT_FLOAT128_TO_INT(src, dst)   0x00C6B29C..0x00C6B2DD (cvtps2dq, 8 x 4 dwords per loop)
//   LIBPK_SSE_CONVERT_FLOAT128_TO_INT(src, dst)    0x00C6B324..0x00C6B357 (cvtps2pi, 16 x 4 dwords per loop, then emms)
// Retail-asm-helper: LIBPK_SSE2_CONVERT_FLOAT128_TO_INT, LIBPK_SSE_CONVERT_FLOAT128_TO_INT
// Retail-asm: 0x00C6B29C `mov ecx,8` + 0x00C6B2A1 `mov eax,[ebp+0Ch]` + 0x00C6B2A4 `mov edx,[ebp+8]` ; the `align 16` jmp-over
//   filler ; 0x00C6B2B0 `cvtps2dq xmm0,[eax]` .. 0x00C6B2BE `cvtps2dq xmm3,[eax+30h]` ; 0x00C6B2C3 `movdqa [edx],xmm0` .. `movdqa
//   [edx+30h],xmm3` ; `add eax,40h ; add edx,40h ; dec ecx ; jne` (the SSE2 loop) and 0x00C6B324 `mov ecx,10h` .. 0x00C6B330
//   `cvtps2pi mm0,[eax]` .. `cvtps2pi mm3,[eax+18h]` ; `movq [edx],mm0` .. `movq [edx+18h],mm3` ; `add eax,20h ; add edx,20h ; dec
//   ecx ; jne` ; 0x00C6B357 `emms` (the SSE / MMX loop).
// Original asm (ASM_RULES rule 2): the GameCODA 2.10 SDK's CODAApiDbg.lib member .\Debug\SalFrame.obj (source
//   Sal\Win32\SalFrame.cpp) records the named code labels `sse2FtoiLoop` and `sseFtoiLoop` in salFrameFloatToInt's CodeView
//   (VC7.1 emits named code labels inside a function only for inline-asm labels), and its release member .\Release\SalFrame.obj
//   equals retail 0x00C6B260 outside relocations (lib_verify.py: one callee relocation, the CPU detection 0x00C52E40, is another SDK
//   build's body, so the row is not library-graded). Retail shape: fixed registers (count in ecx, source eax, destination edx),
//   `align 16` loop heads behind a jmp-over `lea esp,[esp]` filler (VC7.1 never aligns its own loops), the conversions reading
//   memory operands, no `and esp,-16` frame.
// Attempts (ASM_RULES rule 4): the family proof of libpk/MixKernelsSIMD.h (13 intrinsic spellings per macro, 30 plain-C++
//   spellings per family: rebuild/candidates/manual/naming/2026-11-05_asm_helpers_r2/ATTEMPTS_SIMD_HELPERS.tsv); for this site,
//   14 intrinsic spellings (12 distinct of the SSE2 loop, 12 of the SSE loop; graded in the lane, all DIFFER) and the 30 plain-C++ spellings Codex pass 31 graded
//   (its own grades, all DIFFER): rebuild/candidates/manual/batches/2026-11-29_landing_p31d/ATTEMPTS_00C6B260.tsv.
// Semantics (asm and twin compared input by input in rebuild/tests/portable/test_SalFrameFloatToInt.cpp): 128 floats of src to
//   32-bit integers in dst (cvtps2dq / cvtps2pi under MXCSR.RC; the callers set round-to-nearest-even first; NaN and values
//   outside [-2^31, 2^31) give 0x80000000). src and dst are 16-byte aligned (movdqa; the SSE form needs 8) and do not overlap.
//   The SSE form ends with emms. Clobbers eax, ecx, edx.
// Portable twin (FABLE_PORTABLE): plain C++ in fable_portable, round-to-nearest-even through libpk/MixKernelsSIMD.h's
//   CvtFloatToIntNearest (the rounding the callers force; a portable build has no MXCSR state).
// Use: write each macro call as a statement on a line of its own: the retail branch expands to `__asm` statements, and an
//   `__asm` statement runs to the end of its source line (anything after it on that line is read as assembler).
#ifndef FABLE_LIBPK_SALFRAMEFLOATTOINT_H
#define FABLE_LIBPK_SALFRAMEFLOATTOINT_H
#include "libpk/MixKernelsSIMD.h"

#if defined(FABLE_PORTABLE) || defined(FABLE_DUAL_PATH_TEST)
namespace fable_portable
{
    inline void ConvertFloat128ToIntNearestCopy(const void* src, void* dst)
    {
        float f[128]; memcpy(f, src, sizeof f);
        MixInt32 v[128];
        for (int i = 0; i < 128; ++i) v[i] = CvtFloatToIntNearest(f[i]);
        memcpy(dst, v, sizeof v);
    }
}
#endif

#ifdef FABLE_PORTABLE
#define LIBPK_SSE2_CONVERT_FLOAT128_TO_INT(src, dst) \
    fable_portable::ConvertFloat128ToIntNearestCopy((src), (dst))
#define LIBPK_SSE_CONVERT_FLOAT128_TO_INT(src, dst) \
    fable_portable::ConvertFloat128ToIntNearestCopy((src), (dst))
#else
#define LIBPK_SSE2_CONVERT_FLOAT128_TO_INT(src, dst) \
    __asm mov ecx, 8 \
    __asm mov eax, src \
    __asm mov edx, dst \
    __asm align 16 \
    __asm lpk_sf2_next: \
    __asm cvtps2dq xmm0, [eax] \
    __asm cvtps2dq xmm1, [eax + 10h] \
    __asm cvtps2dq xmm2, [eax + 20h] \
    __asm cvtps2dq xmm3, [eax + 30h] \
    __asm movdqa [edx], xmm0 \
    __asm movdqa [edx + 10h], xmm1 \
    __asm movdqa [edx + 20h], xmm2 \
    __asm movdqa [edx + 30h], xmm3 \
    __asm add eax, 40h \
    __asm add edx, 40h \
    __asm dec ecx \
    __asm jne lpk_sf2_next
#define LIBPK_SSE_CONVERT_FLOAT128_TO_INT(src, dst) \
    __asm mov ecx, 16 \
    __asm mov eax, src \
    __asm mov edx, dst \
    __asm align 16 \
    __asm lpk_sf1_next: \
    __asm cvtps2pi mm0, [eax] \
    __asm cvtps2pi mm1, [eax + 8] \
    __asm cvtps2pi mm2, [eax + 10h] \
    __asm cvtps2pi mm3, [eax + 18h] \
    __asm movq [edx], mm0 \
    __asm movq [edx + 8], mm1 \
    __asm movq [edx + 10h], mm2 \
    __asm movq [edx + 18h], mm3 \
    __asm add eax, 20h \
    __asm add edx, 20h \
    __asm dec ecx \
    __asm jne lpk_sf1_next \
    __asm emms
#endif
#endif
