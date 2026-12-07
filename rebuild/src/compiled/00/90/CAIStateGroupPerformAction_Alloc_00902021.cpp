// CAIStateGroup_PerformAction::Alloc() -- the AI state-group factory: new CAIStateGroup_PerformAction (operator new 0x00BFEA1A, 0x18 bytes) with its
//   compiler-generated default constructor inlined: CAIStateGroup_ScriptingBase<CAIStateGroupBase>'s constructor 0x008FE95B, then the
//   CAIStateGroup_PerformAction vftable 0x0128B398
// Leaf: ?Alloc@CAIStateGroup_PerformAction@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902021, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call 0x008FE95B ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_PerformAction@@SIPAVCAIStateGroupBase@@XZ (bound); push 0x18 = sizeof(CAIStateGroup_PerformAction)
//   (Ego_r.pdb, header assert); vftable 0x0128B398 (RTTI .?AVCAIStateGroup_PerformAction@@). The base ctor is the protected
//   ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ (one PDB; 0x008FE95B's self after run uPA).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_PerformAction's default ctor public compiler-generated (R1_CTOR_FLAGS.tsv), so the
//   header's _R1_IMPLICIT_CTOR macro drops the declaration and `new CAIStateGroup_PerformAction` inlines the implicit one, as retail does (the sibling
//   0x008FEF4B form). Option S: the out-of-line ctor row 0x008FEF8B is the same implicit ctor's COMDAT (LNK2005 on a whole link, as the siblings).
#define FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
#define FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_PerformAction.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_PerformAction::Alloc()
{
    return new CAIStateGroup_PerformAction;
}