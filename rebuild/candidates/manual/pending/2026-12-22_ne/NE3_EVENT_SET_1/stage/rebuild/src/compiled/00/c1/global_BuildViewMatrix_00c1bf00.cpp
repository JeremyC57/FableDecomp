// Leaf: ?BuildViewMatrix@@YIXAAVCMatrix3x4@@PAV1@ABVC3DVector@@22@Z
// Flags: /O2 /Oy /W3 /Gr /d2inlT1
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "libpk/SoundPosition.h"

#define FABLE_SOUND_BUILD_VIEW_MATRIX
#include "libpk/SoundPositionTransforms.h"

void FABLE_FASTCALL BuildViewMatrixCaller(CMatrix3x4* target, const C3DVector* position, C3DVector up, C3DVector forward)
{
    CMatrix3x4 matrix;
    BuildViewMatrix(matrix, target, *position, forward, up);
}
