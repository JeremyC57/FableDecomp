// C3DVector::Cross(const C3DVector& other) const -- returns this x other through the hidden result pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25860, length 57 bytes.
// Leaf: ?Cross@C3DVector@@QBE?BV1@ABV1@@Z
// Name: FableWin.pdb ?Cross@C3DVector@@QBE?BV1@ABV1@@Z (0x01D8E950; the only C3DVector cross-product member of either PDB; the body is the
//   cross product with the hidden result pointer, const this, `ret 8`). Naming wave 19: landed as the descriptive CrossProduct.
// Retail bytes: mov eax,[esp+8] ; fld [ecx] ; fmul [eax+4] ; fld [ecx+4] ; fmul [eax] ; fsubp ; (Y) ; (X) ; mov eax,[esp+4] ; fsubp ; fstp [eax] ; fstp [eax+4] ; fstp [eax+8] ; ret 8
// The manifest label "CRightHandedSet::GetRight" is propagated: the body reads `this` as a bare C3DVector and
// takes one more vector by reference (`ret 8` = hidden result + argument), so it is the vector cross product.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "engine/C3DVector.h"

const C3DVector C3DVector::Cross(const C3DVector& vector) const
{
    const C3DVector& o = vector;
    return C3DVector(Y * o.Z - Z * vector.Y,
                     Z * vector.X - o.Z * X,
                     X * vector.Y - Y * vector.X);
}