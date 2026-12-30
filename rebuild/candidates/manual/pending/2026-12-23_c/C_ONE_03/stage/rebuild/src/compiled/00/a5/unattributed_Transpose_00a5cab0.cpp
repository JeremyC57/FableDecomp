// Leaf: ?Transpose@CMatrix4x4@@QAEXXZ
// CMatrix4x4Aligned::Transpose() -- in-place transpose through a 16-byte-aligned stack copy (and esp,-16 frame), row loop with the four column reads unrolled
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5CAB0, length 80 bytes.
// Callees: (none)
// Propagated manifest label rejected: the body copies 16 floats of `this` to an aligned temporary and writes
// m[i][j] = tmp[j][i]; the __declspec(align(16)) matrix is what forces the aligned frame. Written as the
// nested i/j loops: VC7.1 fully unrolls the inner constant loop and keeps the outer one (a single loop
// with the four stores written out is unrolled completely, 143 bytes).
//
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_TRANSPOSE_ONE
#include "engine/CMatrix4x4.h"

void CMatrix4x4::Transpose()
{
    __declspec(align(16)) CMatrix4x4 tmp = *this;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            Data[i][j] = tmp.Data[j][i];
}
