// CTCDiceGame::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCDiceGame@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB407, 16 bytes, `ret 4`, slot 22 of the class table 0x0124093C. Callee: StatGetClassTypeName 0x004D6069.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCDiceGame.h"
#pragma optimize("s", on)

CCharString CTCDiceGame::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
