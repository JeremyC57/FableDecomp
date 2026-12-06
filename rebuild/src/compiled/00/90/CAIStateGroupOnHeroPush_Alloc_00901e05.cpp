// CAIStateGroup_OnHeroPush::Alloc() -- the AI state-group factory: new CAIStateGroup_OnHeroPush (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_OnHeroPush vftable 0x0128AF6C
// Leaf: ?Alloc@CAIStateGroup_OnHeroPush@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901E05, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_OnHeroPush@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_OnHeroPush) (Ego_r.pdb, header assert); vftable 0x0128AF6C (RTTI .?AVCAIStateGroup_OnHeroPush@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_OnHeroPush's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_OnHeroPush` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupOnHeroPush_Update_0092b900.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_ONHEROPUSH_ISRUNNABLE (agent BEH7): the header declared no IsRunnable, so the emitted
//   vftable carried the base slot 11; retail 0x0128AF6C slot 11 is the landed 0x0092B800 ?IsRunnable@CAIStateGroup_OnHeroPush@@UAE_NXZ.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_ONHEROPUSH_ISRUNNABLE
#include "engine/CAIStateGroup_OnHeroPush.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_OnHeroPush::Alloc()
{
    return new CAIStateGroup_OnHeroPush;
}