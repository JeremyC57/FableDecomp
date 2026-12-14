#ifndef FABLE_ENGINE_C3DBOUNDINGBOXOBBSSE_H
#define FABLE_ENGINE_C3DBOUNDINGBOXOBBSSE_H
// Retail-asm-helper: GF_SSE_BOX_INITIALISE_FROM_OBB
// Retail-asm: 0x00ADE334 mov eax,[esp+24h] reads diag_ptr from its frame word.
// Starting at 0x00ADE338 the four diagonals are loaded in order, the low and high
// extrema use MINPS/MAXPS, then 0x00ADE3AC and 0x00ADE3B1 store both four-lane results.
// FableWin lib_3d_bounding_box.obj flags this procedure as containing inline asm.
// Under the game's default MXCSR (nearest-even, gradual underflow), each sum and
// difference is rounded to float. MINPS/MAXPS select the second operand on ties
// and unordered comparisons, including its signed zero or NaN payload.
#if defined(FABLE_PORTABLE) || defined(FABLE_DUAL_PATH_TEST)
namespace fable_portable {
    template<class Vector>
    inline void BoxExtentLane(float center, const Vector* diag, float Vector::*lane,
                              float& lower, float& upper) {
        float plus = center + diag[0].*lane;
        float minus = center - diag[0].*lane;
        lower = plus < minus ? plus : minus;
        upper = plus > minus ? plus : minus;
        for (int i = 1; i < 4; ++i) {
            plus = center + diag[i].*lane;
            minus = center - diag[i].*lane;
            lower = lower < plus ? lower : plus;
            upper = upper > plus ? upper : plus;
            lower = lower < minus ? lower : minus;
            upper = upper > minus ? upper : minus;
        }
    }
    template<class Vector>
    inline void BoxExtentsFromOBB(const Vector& center, const Vector* diag,
                                  Vector& lower, Vector& upper) {
        BoxExtentLane(center.X, diag, &Vector::X, lower.X, upper.X);
        BoxExtentLane(center.Y, diag, &Vector::Y, lower.Y, upper.Y);
        BoxExtentLane(center.Z, diag, &Vector::Z, lower.Z, upper.Z);
        BoxExtentLane(center.W, diag, &Vector::W, lower.W, upper.W);
    }
}
#endif
#ifdef FABLE_PORTABLE
#define GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) \
    fable_portable::BoxExtentsFromOBB(center, diags, lower, upper)
#else
#define FABLE_BOX_CORNER_PAIR(offset) \
    __asm movaps xmm3, [eax+offset] \
    __asm movaps xmm4, xmm2 \
    __asm movaps xmm5, xmm2 \
    __asm addps xmm4, xmm3 \
    __asm subps xmm5, xmm3
#define FABLE_BOX_ACCUMULATE_PAIR(offset) \
    FABLE_BOX_CORNER_PAIR(offset) \
    __asm minps xmm0, xmm4 \
    __asm maxps xmm1, xmm4 \
    __asm minps xmm0, xmm5 \
    __asm maxps xmm1, xmm5
#define GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper) \
    __asm mov eax, diags \
    __asm movaps xmm2, center \
    FABLE_BOX_CORNER_PAIR(0) \
    __asm movaps xmm0, xmm4 \
    __asm movaps xmm1, xmm4 \
    __asm minps xmm0, xmm5 \
    __asm maxps xmm1, xmm5 \
    FABLE_BOX_ACCUMULATE_PAIR(16) \
    FABLE_BOX_ACCUMULATE_PAIR(32) \
    FABLE_BOX_ACCUMULATE_PAIR(48) \
    __asm movaps lower, xmm0 \
    __asm movaps upper, xmm1
#endif
#endif
