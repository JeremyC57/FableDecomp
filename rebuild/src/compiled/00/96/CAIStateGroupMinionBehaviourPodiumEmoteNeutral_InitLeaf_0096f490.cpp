// Leaf: ?InitLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
// Retail: Fable.exe @ 0x0096F490 (mov dword ptr [ecx+0x44],0xbf800000 ; ret): TriggerTime = -1.0f. Ego_r.pdb + FableWin.pdb spelling, retail
//   vftable 0x0128D16C slot 17 = 0x0096F490.
// Port (agent BEH11, T3 beh9rs1-R522-7): rs1 had given the row-local pad struct a vptr (R522-7: a port, not a rename). The row now takes the class
//   from the new shared header engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h (the model the landed Alloc 0x00902E3B declared: polymorphic
//   through CAIStateGroup_MinionBehaviourCrowdBase / CAIStateGroupBase, Ego_r.pdb member TriggerTime +0x44); the row-local class is gone.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_R1_IMPLICIT_CTOR
#include "engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h"
void CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::InitLeaf()
{
    TriggerTime = -1.0f;
}
