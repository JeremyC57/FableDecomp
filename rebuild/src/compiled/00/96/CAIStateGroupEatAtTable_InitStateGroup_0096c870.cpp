// Leaf: ?InitStateGroup@CAIStateGroup_EatAtTable@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe @ 0x0096C870 (mov dword ptr [ecx+0x48],0 ; ret 8): Duration = 0.
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8): was ?InitStateGroup@CAIStateGroup_EatAtTable@@QAEXHH@Z
//   (a stand-in on a row-local pad struct); the PDB spelling (Ego_r + FableWin) at retail vftable slot 13 of CAIStateGroup_EatAtTable / EatAtHome /
//   EatAtTavern. R522-7: the class is polymorphic, so it comes from the new shared header engine/CAIStateGroup_EatAtTable.h (Ego_r.pdb members), not a
//   local pad struct.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CAIStateGroup_EatAtTable.h"
void CAIStateGroup_EatAtTable::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    Duration = 0.0f;
}
