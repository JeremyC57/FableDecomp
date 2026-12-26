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
// Class (account C, 2026-12-26): engine/CAIStateGroup_CleanWork.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FDB7D, the class table 0x01289AEC and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#include "engine/CAIStateGroup_CleanWork.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CleanWork::Alloc()
{
    return new CAIStateGroup_CleanWork;
}
