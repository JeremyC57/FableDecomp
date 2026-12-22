// Leaf: ?TransformPointThroughMirroredFrame@@YA?AVC3DVector@@ABVCMatrix3x4@@0ABV1@@Z
// Flags: /O2 /Oy /W3 /Gr /d2inlT1
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "libpk/SoundPosition.h"

#define FABLE_SOUND_TRANSFORM_POINT
#define FABLE_SOUND_MIRROR_POINT
#include "libpk/SoundPositionTransforms.h"

void FABLE_FASTCALL CallTransformHelperPoint(C3DVector* out, const CMatrix3x4& from, const C3DVector& point, const CMatrix3x4& to, bool mirrored)
{
    if (mirrored)
        *out = TransformPointThroughMirroredFrame(from, to, point);
    else
        *out = TransformHelperPoint(from, point);
}
