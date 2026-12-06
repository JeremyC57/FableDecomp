// CAIStateGroup_OpenAndCloseShop::Alloc() -- the AI state-group factory: new CAIStateGroup_OpenAndCloseShop (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_OpenAndCloseShop vftable 0x0128AC9C
// Leaf: ?Alloc@CAIStateGroup_OpenAndCloseShop@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901C13, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_OpenAndCloseShop@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_OpenAndCloseShop) (Ego_r.pdb); vftable 0x0128AC9C (RTTI .?AVCAIStateGroup_OpenAndCloseShop@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_OpenAndCloseShop's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_OpenAndCloseShop` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_OpenAndCloseShop.h.
//   Direct base CAIStateGroupBase (inlined call to 0x008FD255, as in retail). _R1_DECLS declares Alloc and the retail vftable overrides the
//     FABLE_RETAIL_OPEN_CLOSE_SHOP_PASS29 branch lacks (slots 3 / 11 / 13, landed spellings).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_OPEN_CLOSE_SHOP_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_OPENANDCLOSESHOP_R1_DECLS
#include "engine/CAIStateGroup_OpenAndCloseShop.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_OpenAndCloseShop::Alloc()
{
    return new CAIStateGroup_OpenAndCloseShop;
}