// CAIStateGroup_CreatureGoUnderground::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureGoUnderground (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_CreatureGoUnderground vftable 0x0128A5D8
// Leaf: ?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900FFA, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_CreatureGoUnderground)
//   (Ego_r.pdb: no own members); vftable 0x0128A5D8 (RTTI .?AVCAIStateGroup_CreatureGoUnderground@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CreatureGoUnderground's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): no ctor declared, the implicit one inlines.
// The class has no engine header: declared here as the landed siblings Update 0x00920730 / IsRunnable 0x00920710 declare it (over the polymorphic CAIStateGroupBase
//   with _MEMBERS), with its overrides (Ego_r.pdb + FableWin.pdb, protected virtual): slot 11 IsRunnable 0x00920710, slot 12 Update 0x00920730.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_CreatureGoUnderground : public CAIStateGroupBase {   // RTTI : CAIStateGroupBase
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00900FFA Ego_r.pdb + FableWin.pdb
protected:
    virtual bool IsRunnable();                                          // slot 11 0x00920710
    virtual void Update();                                              // slot 12 0x00920730
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_CreatureGoUnderground) == 0x14);
CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureGoUnderground::Alloc()
{
    return new CAIStateGroup_CreatureGoUnderground;
}