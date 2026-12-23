// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- (vector<CThingObject*>) STLport POD growth insert: allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@PAVCThingObject@@V?$allocator@PAVCThingObject@@@std@@@std@@IAEXPAPAVCThingObject@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074F900, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CThingObject*`; evidence: the landed CTCContainerRewardHero::ReleaseItems caller (`vector<CThingObject*>::_M_insert_overflow(pos, x, __true_type, 1, true) @ 0x0074F900`); Ego_r holds vector<CThingObject*>.
//   Family F007 (32 byte-identical bodies; the same STLport source as family F005, split from it only by the int3 padding):
//   the manifest label "Std_Vector_Insert_Range" is propagated and wrong (no range is inserted). STLport 4.6 `vector<_Tp>::_M_insert_overflow(pos, x,
//   const __true_type&, fill_len, atend)` (the protected POD overload, defined in the class body) verbatim.
// Callees: malloc 0x00BFEA0E (allocator::allocate), memmove 0x00BFEAE6 (__copy_trivial, head and tail), free 0x00BFEA14
//   (_M_clear's deallocate behind its null test).
// Shape: speed TU (the fill loop head aligned with `lea esp,[esp]`): `(max)` through its references (`lea ecx,[esp+20h]` /
//   `jb` / `lea ecx,[esp+0Ch]`), new_start homed in the dead fill_len slot and len in the pushed-ecx local, the fill
//   re-reading x through its reference each pass, then `_M_clear()` and `_M_set()`.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"

class CThingObject;
template void std::vector<CThingObject*>::_M_insert_overflow(CThingObject**, CThingObject* const&, const std::__true_type&, unsigned int, bool);
