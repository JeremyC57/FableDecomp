// C3DVector::operator==(const C3DVector&) -- exact component-wise equality of two vectors (x, then y, then z; any unordered or unequal pair answers 0)
// Leaf: ??8C3DVector@@QBI_NABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C256F0, length 52 bytes. Callers: 0x00C10E8F/0x00C10EA3/
// 0x00C10EB1 (the landed CEnginePrimitiveRenderer2D::SetLightingParameters calls it `__fastcall` on its
// three vector members), 0x00C10F7E, 0x00C20378.
// Shape: a `__fastcall` member (this in ecx, the other vector in edx, plain `ret`); each compare loads the
// right operand first (`fld [edx] ; fld [ecx] ; fucompp ; test ah,44h ; jp`); the `&&` chain shares one
// `xor eax,eax` false tail and the true exit is `mov eax,1` (an int result, not bool).
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_C3DVECTOR_OPERATOR_EQ_BOOL_ONE
#include "engine/C3DVector.h"

bool FABLE_FASTCALL C3DVector::operator==(const C3DVector& other) const
{
    return X == other.X && Y == other.Y && Z == other.Z;
}
