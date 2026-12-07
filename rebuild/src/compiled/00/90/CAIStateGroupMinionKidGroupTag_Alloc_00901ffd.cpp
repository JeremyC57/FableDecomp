// CAIStateGroup_MinionKidGroupTag::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionKidGroupTag (operator new 0x00BFEA1A, 0x30 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionKidGroupTag vftable 0x0128B35C
// Leaf: ?Alloc@CAIStateGroup_MinionKidGroupTag@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901FFD, 36 bytes (/Os: push esi ; push 0x30 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionKidGroupTag@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_MinionKidGroupTag) (Ego_r.pdb, header assert); vftable 0x0128B35C (RTTI .?AVCAIStateGroup_MinionKidGroupTag@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionKidGroupTag's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionKidGroupTag` inlines the implicit one, as retail does (no member initialiser: InitiatedTag / PTCGroupTag / InitialTagPos /
//   StandModeAddedToCreature / FrameLastPlayedIn are left as constructed). Header: the retail branch FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG with
//   _ONREPLACE and the new _VIRTUAL_MODEL (IsStillValid 0x00934100, InitStateGroup 0x00934090), plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionKidGroupTag.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionKidGroupTag::Alloc()
{
    return new CAIStateGroup_MinionKidGroupTag;
}