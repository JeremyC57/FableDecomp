// CAIStateGroup_DeedReactionRootFromSleep::Alloc() -- the AI state-group factory: new CAIStateGroup_DeedReactionRootFromSleep (operator new 0x00BFEA1A, 0x38 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_DeedReactionRoot::CAIStateGroup_DeedReactionRoot 0x00901178 (out of line), then the CAIStateGroup_DeedReactionRootFromSleep vftable 0x0128C9FC
// Leaf: ?Alloc@CAIStateGroup_DeedReactionRootFromSleep@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902ACC, 36 bytes (/Os: push esi ; push 0x38 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_DeedReactionRoot::CAIStateGroup_DeedReactionRoot ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_DeedReactionRootFromSleep@@SIPAVCAIStateGroupBase@@XZ; push 0x38 = sizeof(CAIStateGroup_DeedReactionRootFromSleep) (Ego_r.pdb); vftable 0x0128C9FC (RTTI .?AVCAIStateGroup_DeedReactionRootFromSleep@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_DeedReactionRootFromSleep's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_DeedReactionRootFromSleep` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_DeedReactionRootFromSleep, so it is declared here on engine/CAIStateGroup_DeedReactionRoot.h (its base CAIStateGroup_DeedReactionRoot; Ego_r.pdb sizeof 0x38 = the base's, no own members); virtuals: one per retail vftable slot bound to a CAIStateGroup_DeedReactionRootFromSleep spelling, with that spelling's access.
//   Base: CAIStateGroup_DeedReactionRoot's default ctor is compiler-generated in Ego_r + FableWin; its retail branch (FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT)
//     constructs a real CIntelligentPointer<const CThing> ThingReactingTo (+0x14), so cl keeps the base ctor out of line as retail does (0x00901178).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
// The deleting destructor of CIntelligentPointer<const CThing> is speed-mode code in Fable.exe (0x0048A4F0), this file is size-mode code.
class CThing;
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_DeedReactionRoot.h"
class CAIStateGroup_DeedReactionRootFromSleep : public CAIStateGroup_DeedReactionRoot {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00902ACC Ego_r.pdb + FableWin.pdb
    virtual bool IsRunnable();                                          // slot 11 0x00960F00 Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_DeedReactionRootFromSleep@@UAE_NXZ, the landed row
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_DeedReactionRootFromSleep) == 0x38);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_DeedReactionRootFromSleep::Alloc()
{
    return new CAIStateGroup_DeedReactionRootFromSleep;
}