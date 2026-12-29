// std::vector<CIntelligentPointer<CThingObject> >::_M_insert_overflow(CIntelligentPointer<CThingObject>* pos, const CIntelligentPointer<CThingObject>& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth of an intelligent-pointer vector: move into a size + max(size, n) block with x inserted n times at pos
// Leaf: ?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingObject@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B99E0, 265 bytes, thiscall `ret 14h`.
// Identity (proven): the inline fill_len == 1 copy stores vtable 0x0125A858, RTTI .?AV?$CIntelligentPointer@VCThingObject@@@@ (the 8-byte
//   element CIntelligentPointer<CThingObject>, virtual destructor in slot 0); callers 0x007B9B40, CTCTavernBar::OnInitialActivate 0x007BA550.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x007B8380 (head and tail), CBaseIntelligentPointer() 0x00A01B10,
//   GetPItem 0x00A01B50, SetPItem 0x00A01B90, __uninitialized_fill_n 0x007B8230, the element's virtual destructor (slot 0,
//   `push 0`), free 0x00BFEA14.
// Shape (family K108, representative 0x004AC940): the landed vector<CIntelligentPointer<CThingMarker> >::_M_insert_overflow
//   0x007B6EF0 with this pointee. Model: the shared stlport/fable_containers.h, copy and fill helpers in sight and out of line; explicit instantiation.
// The element class is engine/CIntelligentPointer.h with the copy of the landed 0x007B8230 (the item held in a local), so this unit's copy of
//   __uninitialized_fill_n has retail's registers (x in edi, n in ebx).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL   // the item held in a local, 0x007B8230
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> Ptr;
template void std::vector<Ptr>::_M_insert_overflow(Ptr*, const Ptr&, const std::__false_type&, size_t, bool);
