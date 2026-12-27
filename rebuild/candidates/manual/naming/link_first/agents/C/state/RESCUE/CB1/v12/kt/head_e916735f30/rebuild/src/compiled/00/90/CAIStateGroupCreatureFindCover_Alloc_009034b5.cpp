// CAIStateGroup_CreatureFindCover::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureFindCover (operator new 0x00BFEA1A, 0x4c bytes) with its compiler-generated default constructor inlined: CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase 0x00902FB9, then the CAIStateGroup_CreatureFindCover vftable 0x0128D64C
// Leaf: ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009034B5, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_CreatureFindCover) (Ego_r.pdb, header assert); vftable 0x0128D64C (RTTI .?AVCAIStateGroup_CreatureFindCover@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CreatureFindCover's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_CreatureFindCover` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_CREATUREFINDCOVER_VIRTUAL_MODEL (the landed sibling rows' preamble,
//   e.g. IsCombatStateGroup 0x00903151) plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration, and the add-only
//   FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL (agent BEH59): the base ctor 0x00902FB9 declared so it stays out of line, as retail calls it.
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREFINDCOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL
#include "engine/CAIStateGroup_CreatureFindCover.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureFindCover::Alloc()
{
    return new CAIStateGroup_CreatureFindCover;
}