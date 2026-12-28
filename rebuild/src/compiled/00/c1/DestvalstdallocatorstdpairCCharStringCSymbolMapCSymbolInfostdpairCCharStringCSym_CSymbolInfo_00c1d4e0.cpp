// CMatrix3x4::NormaliseAxes() -- scale the three axis rows of the matrix to unit length
// Leaf: ?NormaliseAxes@CMatrix3x4@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1D4E0, 32 bytes, thiscall; nothing in Fable.exe refers to it.
// Name: descriptive. libpk has no PDB and no type information; the function stands beside the other functions of its matrix (Invert 0x00C1D320). It treats
//    three records of 12 bytes at +0, +0xC and +0x18; FableWin.pdb has no function of this body.
// Callee: CVector3::GetMagnitudeAndNormalise 0x00C258D0 (three times, the length is not used).
#define FABLE_RETAIL_CVECTOR3_GETMAGNITUDEANDNORMALISE
#define FABLE_RETAIL_CMATRIX3X4_NORMALISEAXES
#include "engine/CMatrix3x4.h"
#include "libpk/CGridCursor.h"

void CMatrix3x4::NormaliseAxes()
{
    CVector3* axis = reinterpret_cast<CVector3*>(&E11);
    axis[0].GetMagnitudeAndNormalise();
    axis[1].GetMagnitudeAndNormalise();
    axis[2].GetMagnitudeAndNormalise();
}
