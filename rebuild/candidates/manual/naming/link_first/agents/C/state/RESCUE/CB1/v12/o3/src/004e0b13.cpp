// CTCGatherPointBuilding::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCGatherPointBuilding@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0B13, 16 bytes, `ret 4`, slot 22 of the class table 0x01242264. Callee: StatGetClassTypeName 0x004D4901.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCGatherPointBuilding.h"
#pragma optimize("s", on)

CCharString CTCGatherPointBuilding::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
