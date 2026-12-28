// CVector3::GetMagnitudeAndNormalise() -- scale the vector to unit length and return its old length; the zero vector is left alone and 0 returned
// Leaf: ?GetMagnitudeAndNormalise@CVector3@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C258D0, 151 bytes, thiscall, result on the FPU stack.
// Name: descriptive. libpk has no PDB and no type information; CVector3 is its three-coordinate record in libpk/CGridCursor.h. The game's
//    C3DVector::GetMagnitudeAndNormalise is 0x00A14480, another body without the test for zero.
// Caller: 0x00C1D4E0, for the three axes of a matrix.
// Shape: the three components are copied first; each is compared with 0.0f; the reciprocal of the length is multiplied into the members.
#include <math.h>
#define FABLE_RETAIL_CVECTOR3_GETMAGNITUDEANDNORMALISE
#include "libpk/CGridCursor.h"

float CVector3::GetMagnitudeAndNormalise()
{
    float x = Coordinates.X, y = Coordinates.Y, z = Coordinates.Z;
    if (x == 0.0f && y == 0.0f && z == 0.0f)
        return 0.0f;
    float length = (float)sqrt(x * x + y * y + z * z);
    float inv = 1.0f / length;
    Coordinates.X = x * inv;
    Coordinates.Y = y * inv;
    Coordinates.Z = z * inv;
    return length;
}
