// CAIStateGroup_CreatureRangedCombat2::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureRangedCombat2 (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00900E1E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_CreatureRangedCombat2@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A32, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureRangedCombat2@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_CreatureRangedCombat2) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_CreatureRangedCombat2@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900E1E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CREATURE_RANGED_COMBAT2_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_CREATURERANGEDCOMBAT2_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_CREATURERANGEDCOMBAT2_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_CreatureRangedCombat2.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureRangedCombat2::Alloc()
{
    return new CAIStateGroup_CreatureRangedCombat2;
}