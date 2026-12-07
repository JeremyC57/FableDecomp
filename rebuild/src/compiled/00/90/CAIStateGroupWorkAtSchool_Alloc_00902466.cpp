// CAIStateGroup_WorkAtSchool::Alloc() -- the AI state-group factory: new CAIStateGroup_WorkAtSchool (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_WorkAtSchool vftable 0x0128BC08
// Leaf: ?Alloc@CAIStateGroup_WorkAtSchool@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902466, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WorkAtSchool@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_WorkAtSchool) (Ego_r.pdb, header assert);
//   vftable 0x0128BC08 (RTTI .?AVCAIStateGroup_WorkAtSchool@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_WorkAtSchool's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): no ctor declared, the implicit one inlines.
// Header: the polymorphic branch FABLE_RETAIL_WORKATSCHOOL_MOVE with _INITSTATEGROUP and the new _VIRTUAL_MODEL (slots 3 / 10 / 11 / 12), plus GETNAME_ALLOC.
//   That branch derives CAIStateGroupBase directly; Ego_r's base is CAIStateGroup_WorkBase<CAIStateGroupBase> (no members, no own virtuals: same bytes and slots).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "fable_compiler.h"
#include "engine/CAIStateGroup_WorkAtSchool.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WorkAtSchool::Alloc()
{
    return new CAIStateGroup_WorkAtSchool;
}