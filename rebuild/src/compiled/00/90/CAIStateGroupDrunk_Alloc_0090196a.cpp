// CAIStateGroup_Drunk::Alloc() -- the AI state-group factory: new CAIStateGroup_Drunk (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_Drunk vftable 0x0128A9A4
// Leaf: ?Alloc@CAIStateGroup_Drunk@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090196A, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_Drunk@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_Drunk) (Ego_r.pdb); vftable 0x0128A9A4 (RTTI .?AVCAIStateGroup_Drunk@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_Drunk's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_Drunk` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_Drunk.h.
//   Direct base CAIStateGroupBase (inlined call to 0x008FD255, as in retail). _UPDATE_PASS27 + _CTOR give the retail virtuals; the _CTOR block's
//     default-ctor declaration (the landed tailjmp-era form) is dropped by the R1 wrapper _R1_IMPLICIT_CTOR (both PDBs: compiler-generated);
//     _R1_DECLS declares Alloc.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_UPDATE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_DRUNK_R1_DECLS
#include "engine/CAIStateGroup_Drunk.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_Drunk::Alloc()
{
    return new CAIStateGroup_Drunk;
}