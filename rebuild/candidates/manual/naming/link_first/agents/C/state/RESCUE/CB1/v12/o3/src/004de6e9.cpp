// CTCCreatureItemLevitationBase::HasFrameUpdate() const -- the component wants a call each frame
// Leaf: ?HasFrameUpdate@CTCCreatureItemLevitationBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE6E9, 3 bytes, slot 8 of the class table 0x0124156C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureItemLevitationBase.h"
#pragma optimize("s", on)

bool CTCCreatureItemLevitationBase::HasFrameUpdate() const
{
    return true;
}
