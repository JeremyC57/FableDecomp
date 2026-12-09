// CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose::Alloc() -- the AI state-group factory: new CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase 0x008FF94E (out of line), then the CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose vftable 0x0128B9E4
// Leaf: ?Alloc@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902392, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose) (Ego_r.pdb); vftable 0x0128B9E4 (RTTI .?AVCAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose.h.
//   Base: CAIStateGroup_MeleeCombatNearbyBase's default ctor is compiler-generated in Ego_r + FableWin; its retail branch (FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE)
//     constructs a real CIntelligentPointer<CThingCreatureBase> PEnemy (+0x14), so cl keeps the base ctor out of line as retail does (0x008FF94E);
//     _R1_DECLS opt-ins declare the base's and the class's retail vftable overrides (BEH8 vftable gate).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED   // agent DEF68 (run ora): slot 15 0x0093D720 is protected in both PDBs (MAEXXZ)
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYATTACKWHENVERYCLOSE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYATTACKWHENVERYCLOSE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYATTACKWHENVERYCLOSE_R1_DECLS
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose::Alloc()
{
    return new CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose;
}