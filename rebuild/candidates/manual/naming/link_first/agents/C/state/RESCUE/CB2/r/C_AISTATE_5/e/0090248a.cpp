// CAIStateGroup_TellStory::Alloc() -- the AI state-group factory: new CAIStateGroup_TellStory (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined (CAIStateGroup_WorkAtSchool's, inlined in turn): CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_TellStory vftable 0x0128BC44
// Leaf: ?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090248A, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_TellStory) (Ego_r.pdb: no own members);
//   vftable 0x0128BC44 (RTTI .?AVCAIStateGroup_TellStory@@ : CAIStateGroup_WorkAtSchool).
// Class (account C, 2026-12-26): engine/CAIStateGroup_TellStory.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)
//   and this object holds it.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_TELLSTORY_ALLOC_UNIT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CAIStateGroup_TellStory.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_TellStory::Alloc()
{
    return new CAIStateGroup_TellStory;
}
