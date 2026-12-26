// CAIStateGroup_CleanWork::Alloc() -- the AI state-group factory: new CAIStateGroup_CleanWork (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_Clean::CAIStateGroup_Clean 0x008FDB27 (out of line), then the CAIStateGroup_CleanWork vftable 0x01289AEC
// Leaf: ?Alloc@CAIStateGroup_CleanWork@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFF34, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_Clean::CAIStateGroup_Clean ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CleanWork@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_CleanWork) (Ego_r.pdb);
//   vftable 0x01289AEC (RTTI .?AVCAIStateGroup_CleanWork@@ : CAIStateGroup_Clean).
// No engine header models CAIStateGroup_CleanWork: the class is declared here (landed no-header precedent, e.g. the MinionSitAtWork Alloc 0x0090215C) on
//   the shared engine/CAIStateGroup_Clean.h, with no members of its own (Ego_r.pdb sizeof 0x28 = the base's) and the two retail vftable slots bound to
//   CAIStateGroup_CleanWork spellings (Ego_r + FableWin, protected virtual MAE): slot 11 IsRunnable 0x009174F0 and slot 14 GetBuilding 0x00917DB0, the landed rows.
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CleanWork's default ctor compiler-generated (ctorq.py), so it declares none and
//   `new CAIStateGroup_CleanWork` inlines the implicit one, as retail does; the base ctor ??0CAIStateGroup_Clean@@QAE@XZ is user-declared public in both
//   type records, so it is declared (the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR, agent BEH12) and called out of line, the landed row 0x008FDB27.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_Clean.h"
class CAIStateGroup_CleanWork : public CAIStateGroup_Clean {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FFF34 Ego_r.pdb + FableWin.pdb
protected:
    virtual bool IsRunnable();                                          // slot 11 0x009174F0 ?IsRunnable@CAIStateGroup_CleanWork@@MAE_NXZ, the landed row
    virtual CThingBuilding* GetBuilding();                              // slot 14 0x00917DB0 ?GetBuilding@CAIStateGroup_CleanWork@@MAEPAVCThingBuilding@@XZ, the landed row
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_CleanWork) == 0x28);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CleanWork::Alloc()
{
    return new CAIStateGroup_CleanWork;
}