// CAIStateGroup_CreatureAdvanceInCover::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureAdvanceInCover (operator new 0x00BFEA1A, 0x4c bytes) with its compiler-generated default constructor inlined: CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase 0x00902FB9, then the CAIStateGroup_CreatureAdvanceInCover vftable 0x0128D4E4
// Leaf: ?Alloc@CAIStateGroup_CreatureAdvanceInCover@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009033A4, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureAdvanceInCover@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_CreatureAdvanceInCover) (Ego_r.pdb, header assert); vftable 0x0128D4E4 (RTTI .?AVCAIStateGroup_CreatureAdvanceInCover@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CreatureAdvanceInCover's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_CreatureAdvanceInCover` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_CREATUREADVANCEINCOVER_VIRTUAL_MODEL (the landed sibling rows' preamble,
//   e.g. IsCombatStateGroup 0x00903151) plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration, and the add-only
//   FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL (agent BEH59): the base ctor 0x00902FB9 declared so it stays out of line, as retail calls it.
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREADVANCEINCOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL
#include "engine/CAIStateGroup_CreatureAdvanceInCover.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureAdvanceInCover::Alloc()
{
    return new CAIStateGroup_CreatureAdvanceInCover;
}