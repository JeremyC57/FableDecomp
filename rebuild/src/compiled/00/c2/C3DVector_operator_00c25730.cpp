// C3DVector::operator!=(const C3DVector&) const -- inequality of two vectors: true as soon as one component pair (x, y, z in order) is not equal
// Leaf: ??9C3DVector@@QBI_NABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25730, length 52 bytes. Caller: 0x00C3722A (CGridCursor::Update, which tests al).
// Identity: the operator FableWin publishes as ??9C3DVector@@QBE_NABV0@@Z (bool result); libpk's copy is the __fastcall
//   one the shared engine/C3DVector.h declares under FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32 (C32X s4ai respell).
// Shape: this in ecx, the other vector in edx, plain `ret`; right operand loaded first in each compare, `||` chain with
//   the shared true tail after the false exit.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "engine/C3DVector.h"

bool __fastcall C3DVector::operator!=(const C3DVector& other) const
{
    return X != other.X || Y != other.Y || Z != other.Z;
}
