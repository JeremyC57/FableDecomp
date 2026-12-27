// CTCPlot::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCPlot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB451, 16 bytes, `ret 4`, slot 22 of the class table 0x012409B4. Callee: StatGetClassTypeName 0x004D608F.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCPlot.h"
#pragma optimize("s", on)

CCharString CTCPlot::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
