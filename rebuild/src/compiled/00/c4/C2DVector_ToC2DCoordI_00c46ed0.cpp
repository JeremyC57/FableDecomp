// C2DVector::ToC2DVectorI() const -- float point to integer point by value
// Leaf: ?ToC2DVectorI@C2DVector@@QBE?AUC2DVectorI@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46ED0, 37 bytes, thiscall, hidden result pointer, `ret 4`; no caller and no stored address in Fable.exe.
// Descriptive name: libpk is in no PDB. The function stands among the vector functions of libpk (0x00C46DC0 to 0x00C46F20) and is the opposite of C2DVectorI::ToC2DVectorF 0x00C620B0.
//   It was named C2DVector::ToC2DCoordI before; that is 0x00405F40, in the object of the user profiles (FableWin.pdb).
// Callee: __ftol2 0x00BFEA70, for Y first.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_TOC2DVECTORI
#define FABLE_RETAIL_C2DVECTORI_XY
#include "engine/C2DVector.h"
#include "libpk/CRegionVisitors.h"

C2DVectorI C2DVector::ToC2DVectorI() const
{
    return C2DVectorI((long)X, (long)Y);
}
