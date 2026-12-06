// CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x00900F5E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A5E, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900F5E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_CREATURERANGEDCOMBATFIREATSPECIFICTARGETS
#include "engine/CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets::Alloc()
{
    return new CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets;
}