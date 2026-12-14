// GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) -- the hand-written SSE block of C3DBoundingBox::InitialiseFromOBB
// (0x00ADE080, Ego_r.pdb / FableWin.pdb / Ego_d ?InitialiseFromOBB@C3DBoundingBox@@QAEXABV1@ABVCMatrix3x4@@@Z, GEnableSIMD arm),
// isolated as a macro: the axis-aligned extents of an oriented box from its transformed centre and four transformed half
// diagonals. Each diagonal gives two corners, centre + diagonal and centre - diagonal; lower / upper are the per-lane minimum /
// maximum over the eight corners, all four lanes at once.
// Retail-asm-helper: GF_SSE_BOX_INITIALISE_FROM_OBB
// Retail-asm: 0x00ADE329 `lea eax,[esp+0B0h]` + 0x00ADE330 `mov [esp+24h],eax` + 0x00ADE334 `mov eax,[esp+24h]` (the
//   diagonal pointer stored to its frame word and read straight back into the same register, nothing between: the operand of
//   an inline-asm block) + 0x00ADE338 `movaps xmm2,[esp+40h]` + 0x00ADE33D `movaps xmm3,[eax]` + 0x00ADE340 `movaps xmm4,xmm2` +
//   0x00ADE343 `movaps xmm5,xmm2` + 0x00ADE346 `addps xmm4,xmm3` + 0x00ADE349 `subps xmm5,xmm3` + 0x00ADE34C `movaps xmm0,xmm4` +
//   0x00ADE34F `movaps xmm1,xmm4` + 0x00ADE352 `minps xmm0,xmm5` + 0x00ADE355 `maxps xmm1,xmm5`, then three times
//   (0x00ADE358 / 0x00ADE374 / 0x00ADE390) `movaps xmm3,[eax+10h|20h|30h]` ; `movaps xmm4,xmm2` ; `movaps xmm5,xmm2` ; `addps
//   xmm4,xmm3` ; `subps xmm5,xmm3` ; `minps xmm0,xmm4` ; `maxps xmm1,xmm4` ; `minps xmm0,xmm5` ; `maxps xmm1,xmm5`, and
//   0x00ADE3AC `movaps [esp+10h],xmm0` + 0x00ADE3B1 `movaps [esp+60h],xmm1` (40 instructions, 0x00ADE334..0x00ADE3B5).
// Operands: center -- a 16-byte aligned four-float local (C4DVector X, Y, Z, W), read in place; diags -- a pointer local naming a
//   16-byte aligned array of four such vectors (the asm loads the pointer from its frame word); lower, upper -- 16-byte aligned
//   four-float locals, written whole. Clobbers eax, xmm0..xmm5.
// Semantics (IEEE single per lane, the game's MXCSR: round to nearest even, no flush-to-zero, no denormals-are-zero): for each lane
//   p_i = c + d_i and m_i = c - d_i (each rounded to float), i = 0..3; lower = minps(p_0, m_0), upper = maxps(p_0, m_0), then for
//   i = 1..3 lower = minps(minps(lower, p_i), m_i) and upper = maxps(maxps(upper, p_i), m_i), where minps(a, b) = a < b ? a : b and
//   maxps(a, b) = a > b ? a : b (the second operand on equal values, so +0 / -0 ties keep the second, and on any NaN). A NaN
//   operand of one sum or difference propagates its payload; when both operands are NaN SSE returns the first one's, which the
//   twin leaves to the compiler (no bounding box holds two NaN payloads).
// Portable twin (FABLE_PORTABLE): plain C++ in fable_portable, the same operation order lane by lane (named X / Y / Z / W members,
//   no indexing across members); test rebuild/tests/portable/test_C3DBoundingBoxOBBSSE.cpp (asm, asm v twin, twin alone, g++).
// Use: write each macro call as a statement on a line of its own: the retail branch expands to `__asm` statements, and an `__asm`
//   statement runs to the end of its source line (anything after it on that line is read as assembler). Declare the four vector
//   operands GF_SSE_OBB_ALIGN16.
// Proven (2026-12-14, rebuild/candidates/manual/pending/2026-12-14_pass33_rows/g09/README.md):
//   - The homed operand: 0x00ADE330 / 0x00ADE334 store the diagonal pointer and reload it into eax with nothing between, and no
//     later instruction reads [esp+24h]. This is the inline-asm operand shape of the landed helpers CMatrix4x4InterpolateSSE.h
//     (0x00A5CF04 / 0x00A5CF16, also a realigned GEnableSIMD frame) and C3DBoundingBoxSSE.h (0x00B4981A / 0x00B4981F). VC7.1
//     never emits it from C++ or intrinsics: re-measured on the two closest <xmmintrin.h> spellings of this row (g09
//     ATTEMPTS.tsv), which keep the array address in a register and never home it.
//   - The compiler's own record: Ego_r.pdb S_FRAMEPROC of InitialiseFromOBB has `has inline asm`; the five other functions of
//     lib_3d_bounding_box.obj (InitialiseFromSphere, CalculateMatrix, IntersectsSolid, BuildFromPoints x2) do not. The flag is
//     set the same way on the landed asm precedent CMatrix4x4::AlignedSetInterpolate (lib_matrix_4x4.obj).
//   - An independent build: FableWin.exe (the VC10 debug build, /Od, its inline members called out of line) holds the same 40
//     instructions at 0x03313973..0x033139F0, homed pointer included (0x0331396D `mov [ebp-0D0h],ecx` + 0x03313973 `mov
//     eax,[ebp-0D0h]`), with the same register assignment; only the frame slots differ (ebp-relative). An optimiser does not give
//     one register schedule at /Od and /O2 under two compiler versions; verbatim inline asm does.
//   - Attempts: plain C++ cannot emit packed SIMD at all under VC7.1 (no vectoriser; 210 spellings,
//     rebuild/candidates/manual/naming/2026-11-05_asm_helpers_r2/ATTEMPTS_UNIVERSAL.tsv). Whole-row spellings of this row, all
//     DIFFER: Codex 36 plain C++, 24 intrinsic and 24 matrix-order variants (OBB_SHAPES.tsv, OBB_EXTRA.tsv), the row agent's 4
//     intrinsic (obb/ATTEMPTS.tsv); best 2739 v 2735.
//   Register choice and scheduling (centre in xmm2, both centre copies before both ops) are recorded as residue, not as proof.
#ifndef FABLE_ENGINE_C3DBOUNDINGBOXOBBSSE_H
#define FABLE_ENGINE_C3DBOUNDINGBOXOBBSSE_H

#ifdef _MSC_VER
#define GF_SSE_OBB_ALIGN16 __declspec(align(16))
#else
#define GF_SSE_OBB_ALIGN16 __attribute__((aligned(16)))
#endif

#if defined(FABLE_PORTABLE) || defined(FABLE_DUAL_PATH_TEST)
namespace fable_portable
{
    inline float SseObbMinps(float a, float b) { return a < b ? a : b; }
    inline float SseObbMaxps(float a, float b) { return a > b ? a : b; }
    template<class Vector>
    inline void BoxExtentLaneFromOBB(float center, const Vector* diags, float Vector::*lane, float& lower, float& upper)
    {
        float plus = center + diags[0].*lane;
        float minus = center - diags[0].*lane;
        float lo = SseObbMinps(plus, minus);
        float hi = SseObbMaxps(plus, minus);
        for (int i = 1; i < 4; ++i) {
            plus = center + diags[i].*lane;
            minus = center - diags[i].*lane;
            lo = SseObbMinps(lo, plus);
            hi = SseObbMaxps(hi, plus);
            lo = SseObbMinps(lo, minus);
            hi = SseObbMaxps(hi, minus);
        }
        lower = lo;
        upper = hi;
    }
    template<class Vector>
    inline void BoxExtentsFromOBBSSE(const Vector& center, const Vector* diags, Vector& lower, Vector& upper)
    {
        Vector lo, hi;
        BoxExtentLaneFromOBB(center.X, diags, &Vector::X, lo.X, hi.X);
        BoxExtentLaneFromOBB(center.Y, diags, &Vector::Y, lo.Y, hi.Y);
        BoxExtentLaneFromOBB(center.Z, diags, &Vector::Z, lo.Z, hi.Z);
        BoxExtentLaneFromOBB(center.W, diags, &Vector::W, lo.W, hi.W);
        lower = lo;
        upper = hi;
    }
}
#define FABLE_PORTABLE_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) \
    fable_portable::BoxExtentsFromOBBSSE((center), (diags), (lower), (upper))
#endif

#ifdef FABLE_PORTABLE
#define GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) \
    FABLE_PORTABLE_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper)
#else
// One diagonal at [eax+offset]: xmm4 = centre + diagonal, xmm5 = centre - diagonal (centre in xmm2).
#define GF_SSE_OBB_CORNER_PAIR(offset) \
    __asm movaps xmm3, [eax+offset] \
    __asm movaps xmm4, xmm2 \
    __asm movaps xmm5, xmm2 \
    __asm addps xmm4, xmm3 \
    __asm subps xmm5, xmm3
// The next diagonal's two corners folded into the running extents (minimum in xmm0, maximum in xmm1).
#define GF_SSE_OBB_ACCUMULATE_PAIR(offset) \
    GF_SSE_OBB_CORNER_PAIR(offset) \
    __asm minps xmm0, xmm4 \
    __asm maxps xmm1, xmm4 \
    __asm minps xmm0, xmm5 \
    __asm maxps xmm1, xmm5
#define GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) \
    __asm mov eax, diags \
    __asm movaps xmm2, center \
    GF_SSE_OBB_CORNER_PAIR(0) \
    __asm movaps xmm0, xmm4 \
    __asm movaps xmm1, xmm4 \
    __asm minps xmm0, xmm5 \
    __asm maxps xmm1, xmm5 \
    GF_SSE_OBB_ACCUMULATE_PAIR(16) \
    GF_SSE_OBB_ACCUMULATE_PAIR(32) \
    GF_SSE_OBB_ACCUMULATE_PAIR(48) \
    __asm movaps lower, xmm0 \
    __asm movaps upper, xmm1
#endif

#endif  // FABLE_ENGINE_C3DBOUNDINGBOXOBBSSE_H
