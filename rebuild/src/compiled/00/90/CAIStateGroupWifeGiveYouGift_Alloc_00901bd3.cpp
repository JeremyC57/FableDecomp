// CAIStateGroup_WifeGiveYouGift::Alloc() -- the AI state-group factory: new CAIStateGroup_WifeGiveYouGift (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (out of line), then the CAIStateGroup_WifeGiveYouGift vftable 0x0128AC48
// Leaf: ?Alloc@CAIStateGroup_WifeGiveYouGift@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901BD3, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WifeGiveYouGift@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_WifeGiveYouGift) (Ego_r.pdb); vftable 0x0128AC48 (RTTI .?AVCAIStateGroup_WifeGiveYouGift@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_WifeGiveYouGift's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_WifeGiveYouGift` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_WifeGiveYouGift.h.
//   Direct base CAIStateGroupBase (inlined call to 0x008FD255, as in retail). FABLE_RETAIL_WIFE_GIFT_UPDATE_PASS24 + _CTOR give the retail virtuals; the
//     _CTOR block's default-ctor declaration (the landed tailjmp-era form) is dropped by the R1 wrapper _R1_IMPLICIT_CTOR (both PDBs:
//     compiler-generated); _R1_DECLS declares Alloc.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_WIFE_GIFT_UPDATE_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_WIFEGIVEYOUGIFT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_WIFEGIVEYOUGIFT_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_WIFEGIVEYOUGIFT_R1_DECLS
#include "engine/CAIStateGroup_WifeGiveYouGift.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WifeGiveYouGift::Alloc()
{
    return new CAIStateGroup_WifeGiveYouGift;
}