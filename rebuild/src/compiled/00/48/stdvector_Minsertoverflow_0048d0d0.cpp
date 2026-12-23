// std::vector<CThingHolySite*>::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- STLport POD growth insert:
//   allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail unless atend, free the old block
// Leaf: ?_M_insert_overflow@?$vector@PAVCThingHolySite@@V?$allocator@PAVCThingHolySite@@@std@@@std@@IAEXPAPAVCThingHolySite@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0048D0D0, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Name: the element is CThingHolySite*: both callers, 0x0048D5C0 and 0x004ADCB0, are the for_each over CFillListIfPlayerStart, whose member is
//   vector<CThingHolySite*>& Sites (Ego_r.pdb). Was a placeholder element.
// Callees: malloc 0x00BFEA0E, memmove 0x00BFEAE6 (head and tail), free 0x00BFEA14.
// Body: the shared STLport template, explicitly instantiated (the form of 0x00B389D0, whose 216 bytes are equal apart from the relocated fields).
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
class CThingHolySite;
template void std::vector<CThingHolySite*>::_M_insert_overflow(CThingHolySite**, CThingHolySite* const&, const std::__true_type&, unsigned int, bool);
