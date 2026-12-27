// CTCCreatureItemLevitationHero::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCCreatureItemLevitationHero@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE75A, 16 bytes, `ret 4`, slot 22 of the class table 0x0124167C. Callee: StatGetClassTypeName 0x004D45A1.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCCreatureItemLevitationHero.h"
#pragma optimize("s", on)

CCharString CTCCreatureItemLevitationHero::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
