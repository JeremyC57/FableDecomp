// CAIStateGroup_MinionGuardHeardYellForHelp::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardHeardYellForHelp (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_MinionGuardHeardYellForHelp vftable 0x01289228
// Leaf: ?Alloc@CAIStateGroup_MinionGuardHeardYellForHelp@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF3D8, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardHeardYellForHelp@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_MinionGuardHeardYellForHelp) (Ego_r.pdb); vftable 0x01289228 (RTTI .?AVCAIStateGroup_MinionGuardHeardYellForHelp@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionGuardHeardYellForHelp's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionGuardHeardYellForHelp` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_MinionGuardHeardYellForHelp.h.
//   Direct base CAIStateGroupBase (inlined call to 0x008FD255, as in retail). The header declares the ctor and the virtual dtor unconditionally; both are
//     compiler-generated in Ego_r + FableWin, so the R1 wrappers _R1_IMPLICIT_CTOR / _R1_IMPLICIT_DTOR (add-only #ifndef lines) drop them for this row.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_R1_IMPLICIT_DTOR
#include "engine/CAIStateGroup_MinionGuardHeardYellForHelp.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardHeardYellForHelp::Alloc()
{
    return new CAIStateGroup_MinionGuardHeardYellForHelp;
}