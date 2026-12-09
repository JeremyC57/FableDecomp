// CAIStateGroup_MeleeCombatNearby2::Alloc() -- the AI state-group factory: new CAIStateGroup_MeleeCombatNearby2 (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase 0x008FF94E (out of line), then the CAIStateGroup_MeleeCombatNearby2 vftable 0x0128B99C
// Leaf: ?Alloc@CAIStateGroup_MeleeCombatNearby2@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090236E, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MeleeCombatNearby2@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MeleeCombatNearby2) (Ego_r.pdb; the opt-in branch asserts it); vftable 0x0128B99C (RTTI .?AVCAIStateGroup_MeleeCombatNearby2@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MeleeCombatNearby2's default ctor compiler-generated, so the class declares none and
//   `new CAIStateGroup_MeleeCombatNearby2` inlines the implicit one, as retail does. Model: the landed sibling Allocs 0x00902DB9 / 0x00902392 (the base's retail
//   branch constructs a real CIntelligentPointer<CThingCreatureBase> PEnemy, so cl keeps the base ctor out of line as retail does, 0x008FF94E), with the class's
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS (engine/CAIStateGroup_MeleeCombatNearby2.h: the retail vftable overrides and Alloc).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED   // agent DEF68 (run ora): slot 15 0x0093D720 is protected in both PDBs (MAEXXZ)
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby2.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MeleeCombatNearby2::Alloc()
{
    return new CAIStateGroup_MeleeCombatNearby2;
}