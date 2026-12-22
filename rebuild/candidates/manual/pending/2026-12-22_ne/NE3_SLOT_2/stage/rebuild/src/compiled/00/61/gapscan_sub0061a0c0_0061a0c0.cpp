// CTCInventoryQuests::GetIsEnabled() const -- IsGuildValid (+0x14C)
// Leaf: ?GetIsEnabled@CTCInventoryQuests@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061A0C0, thiscall.
// Identity: slot 75 of the class's retail RTTI vftable 0x012585B4; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_GETISENABLED
#include "engine/CTCInventoryQuests.h"

bool CTCInventoryQuests::GetIsEnabled() const
{
    return IsGuildValid;
}
