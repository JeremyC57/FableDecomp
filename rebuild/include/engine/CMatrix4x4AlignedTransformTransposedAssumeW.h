#ifdef FABLE_RETAIL_MATRIX_ALIGNED_TRANSPOSE_MEMBER_PASS33
#ifndef FABLE_MATRIX_ALIGNED_TRANSPOSE_INL
#define FABLE_MATRIX_ALIGNED_TRANSPOSE_INL
#include "engine/CMatrix4x4TransformSSE.h"
extern bool GEnableSIMD;

// Same two-pointer member as 00A5CB90. Both Ego releases and FableWin call
// the SIMD availability flag GEnableSIMD. This is the same cell as in the box.
#ifdef _MSC_VER
#define FABLE_TRANSPOSE_ALIGN16 __declspec(align(16))
#else
#define FABLE_TRANSPOSE_ALIGN16 __attribute__((aligned(16)))
#endif
inline void CMatrix4x4::AlignedTransformTransposedAssumeW(const C4DVector* src, C4DVector* dest, unsigned long count, float w) const
{
    if (GEnableSIMD) {
        unsigned long blocks = count >> 2;
        if (blocks != 0) {
            const CMatrix4x4* self = this;
            FABLE_TRANSPOSE_ALIGN16 CMatrix4x4 expandedRows[4];
            FABLE_TRANSPOSE_ALIGN16 C4DVector tempRows[4];
            FABLE_TRANSPOSE_ALIGN16 C4DVector wwww(w, w, w, w);
            CMatrix4x4* expanded = expandedRows;
            C4DVector* temp = tempRows;
            GF_SSE_MATRIX_ALIGNED_TRANSFORM_TRANSPOSED_ASSUME_W(self, expanded, blocks, src, dest, temp, wwww);
            dest += blocks * 4;
            src += blocks * 4;
            count &= 3;
        }
    }
    for (; count != 0; --count) {
        TransformTransposedAssumeW(*src, *dest, w);
        ++dest;
        ++src;
    }
}
#undef FABLE_TRANSPOSE_ALIGN16
#endif

#endif
