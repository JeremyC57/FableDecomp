// CAIStateGroup_MeleeCombatNearby::Alloc() -- the AI state-group factory: new CAIStateGroup_MeleeCombatNearby (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase 0x008FF94E (out of line), then the CAIStateGroup_MeleeCombatNearby vftable 0x0128D05C
// Leaf: ?Alloc@CAIStateGroup_MeleeCombatNearby@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902DB9, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MeleeCombatNearbyBase::CAIStateGroup_MeleeCombatNearbyBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MeleeCombatNearby@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MeleeCombatNearby) (Ego_r.pdb); vftable 0x0128D05C (RTTI .?AVCAIStateGroup_MeleeCombatNearby@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MeleeCombatNearby's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MeleeCombatNearby` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_MeleeCombatNearby.h.
//   Base: CAIStateGroup_MeleeCombatNearbyBase's default ctor is compiler-generated in Ego_r + FableWin; its retail branch (FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE)
//     constructs a real CIntelligentPointer<CThingCreatureBase> PEnemy (+0x14), so cl keeps the base ctor out of line as retail does (0x008FF94E);
//     _R1_DECLS opt-ins declare the base's and the class's retail vftable overrides (BEH8 vftable gate).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED   // agent DEF68 (run ora): slot 15 0x0093D720 is protected in both PDBs (MAEXXZ)
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_R1_DECLS
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MeleeCombatNearby::Alloc()
{
    return new CAIStateGroup_MeleeCombatNearby;
}