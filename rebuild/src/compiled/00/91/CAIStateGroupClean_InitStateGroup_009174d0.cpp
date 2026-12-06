// Leaf: ?InitStateGroup@CAIStateGroup_Clean@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe @ 0x009174D0 (xor eax,eax ; mov [ecx+0x24],al ; mov [ecx+0x20],eax ; mov [ecx+0x14],al ; mov [ecx+0x15],al ; ret 8).
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8): was ?InitStateGroup@CAIStateGroup_Clean@@QAEXHH@Z
//   (a stand-in on a row-local pad struct); the PDB spelling (Ego_r + FableWin) at retail vftable slot 13 of CAIStateGroup_Clean / CleanHouse /
//   CleanWork. R522-7: the class is polymorphic, so it comes from the new shared header engine/CAIStateGroup_Clean.h (Ego_r.pdb members), not a
//   local pad struct. Stores in retail order: Initialised, GroundFloorZPos, Cleaning, KneelingIntoCleaning.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_Clean.h"
void CAIStateGroup_Clean::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    Initialised = false;
    GroundFloorZPos = 0.0f;
    Cleaning = false;
    KneelingIntoCleaning = false;
}
