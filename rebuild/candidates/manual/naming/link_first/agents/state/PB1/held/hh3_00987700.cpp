// Leaf: ??0CMatrix4x4@@QAE@XZ
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ?M@C00987700@@QAEPAU1@XZ to the FableWin.pdb spelling ??0CMatrix4x4@@QAE@XZ that
//   the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body from the copy owner
//   0x00A5CB90's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline + address-of home); comdat_cmp
//   IDENTICAL to 0x00A5CB90's copy, grade MATCH.
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#include "engine/CMatrix4x4.h"
#define FABLE_RETAIL_MATRIX_ALIGNED_TRANSPOSE_MEMBER_PASS33
#include "engine/CMatrix4x4AlignedTransformTransposedAssumeW.h"
namespace {
template<class T> struct MatrixTransform {
    typedef void (T::*Transform)(const C4DVector*, C4DVector*, unsigned long, float) const;
    static Transform Member() { return &T::AlignedTransformTransposedAssumeW; }
};
}

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x00987700 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CMatrix4x4* ConstructOne()
{
    return new CMatrix4x4();
}
#pragma inline_depth()
}