// CAIStateGroup_TellStory::Alloc() -- the AI state-group factory: new CAIStateGroup_TellStory (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined (CAIStateGroup_WorkAtSchool's, inlined in turn): CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_TellStory vftable 0x0128BC44
// Leaf: ?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090248A, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_TellStory) (Ego_r.pdb: no own members);
//   vftable 0x0128BC44 (RTTI .?AVCAIStateGroup_TellStory@@ : CAIStateGroup_WorkAtSchool).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_TellStory's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): no ctor declared, the implicit one inlines.
// The class has no engine header: declared here over engine/CAIStateGroup_WorkAtSchool.h (as 0x00902466), with its own overrides (Ego_r.pdb + FableWin.pdb,
//   protected virtual): slot 11 IsRunnable 0x00942D40, slot 12 Update 0x00942EE0; slots 3 / 10 / 13 stay WorkAtSchool's.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "fable_compiler.h"
#include "engine/CAIStateGroup_WorkAtSchool.h"
class CAIStateGroup_TellStory : public CAIStateGroup_WorkAtSchool {   // RTTI : CAIStateGroup_WorkAtSchool
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x0090248A Ego_r.pdb + FableWin.pdb
protected:
    virtual bool IsRunnable();                                          // slot 11 0x00942D40
    virtual void Update();                                              // slot 12 0x00942EE0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_TellStory) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_TellStory::Alloc()
{
    return new CAIStateGroup_TellStory;
}