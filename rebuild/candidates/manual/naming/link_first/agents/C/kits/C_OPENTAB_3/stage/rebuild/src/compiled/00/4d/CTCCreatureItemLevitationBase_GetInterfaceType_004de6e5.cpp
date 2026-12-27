// CTCCreatureItemLevitationBase::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCCreatureItemLevitationBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE6E5, 4 bytes, slot 21 of the class table 0x0124156C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureItemLevitationBase.h"
#pragma optimize("s", on)

ETCInterfaceType CTCCreatureItemLevitationBase::GetInterfaceType() const
{
    return TCI_CREATURE_ITEM_LEVITATION;
}
