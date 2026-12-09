// Leaf: ?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2@@MBE?AW4EAIStateGroupType@@XZ
// Header route (agent BEH61, 2026-12-07): defined on the real class of engine/CAIStateGroup_MeleeCombatNearby2.h (was the stand-in
//   ?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2_Methods@@QAEHXZ); retail vftable 0x0128B99C slot 8 (RTTI .?AVCAIStateGroup_MeleeCombatNearby2@@) names
//   this member at this address; FableWin.pdb ?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2@@MBE?AW4EAIStateGroupType@@XZ (one PDB: protected virtual const).
//   Declared by the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS on the base's R1_DECLS branch (as the landed sibling 0x008FF9D2). Bytes unchanged.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED   // agent DEF68 (run ora): slot 15 0x0093D720 is protected in both PDBs (MAEXXZ)
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS
#pragma optimize("s",on)
// Constant-return member: returns 1. __fastcall this=ecx.
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby2.h"
EAIStateGroupType CAIStateGroup_MeleeCombatNearby2::GetStateGroupType() const { return (EAIStateGroupType)1; }
