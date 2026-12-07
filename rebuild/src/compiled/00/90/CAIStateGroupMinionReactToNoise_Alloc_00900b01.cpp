// CAIStateGroup_MinionReactToNoise::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToNoise (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionReactToNoise vftable 0x0128A104
// Leaf: ?Alloc@CAIStateGroup_MinionReactToNoise@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900B01, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToNoise@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_MinionReactToNoise) (Ego_r.pdb, header assert); vftable 0x0128A104 (RTTI .?AVCAIStateGroup_MinionReactToNoise@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionReactToNoise's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionReactToNoise` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL (the landed sibling
//   Initialise 0x0091CC90's preamble after rN1, plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionReactToNoise.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToNoise::Alloc()
{
    return new CAIStateGroup_MinionReactToNoise;
}