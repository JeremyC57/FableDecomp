// std::__uninitialized_copy of CTCShop::GoodsPlace -- copies [first, last) of 0x24-byte records into raw storage, returns the advanced result
// Leaf: ??$__uninitialized_copy@PBUGoodsPlace@CTCShop@@PAU12@@std@@YIPAUGoodsPlace@CTCShop@@PBU12@0PAU12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007770C0, length 93 bytes (`ret 8`).
// Identity: the body is a null-tested
//   placement copy (an uninitialized copy, not an assignment). The element
//   is the 0x24-byte record of the landed `__uninitialized_fill_n` 0x00776BC0 in the same TU (same model reused).
// Caller: the vector range constructor 0x00777430.
//   edx, result + the tag reference on the stack, `ret 8`); the placement new keeps the `test eax,eax` null test on the
//   destination and the advanced result is returned.
//   The element has a memberwise USER copy constructor holding a 3-long record with its own user copy constructor:
//   VC7.1 then keeps a second induction pair (`lea edi,[eax+20h] ; lea esi,[ecx+20h]`, = &record + 8) and copies
//   words +4..+0x20 relative to it; the first word goes through ecx/eax directly. A flat POD gives `rep movsd`,
//   a flat memberwise copy constructor gives plain [ecx+N] moves (both tried).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0076F8E0 of the same function)
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CTCShop.h"
template CTCShop::GoodsPlace * __fastcall std::__uninitialized_copy<CTCShop::GoodsPlace const *, CTCShop::GoodsPlace *>(CTCShop::GoodsPlace const *, CTCShop::GoodsPlace const *, CTCShop::GoodsPlace *, std::__false_type const&);
