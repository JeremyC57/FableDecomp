// CTCGatherPointRadialArea::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCGatherPointRadialArea@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0B3B, 16 bytes, `ret 4`, slot 22 of the class table 0x012422E4. Callee: StatGetClassTypeName 0x004D4914.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointRadialArea.h"
#pragma optimize("s", on)

CCharString CTCGatherPointRadialArea::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
