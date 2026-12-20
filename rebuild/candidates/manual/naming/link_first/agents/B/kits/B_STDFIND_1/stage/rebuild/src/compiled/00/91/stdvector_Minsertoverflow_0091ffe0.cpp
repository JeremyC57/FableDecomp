// std::vector<const CThingObject*>::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len,
//   bool atend) -- STLport 4.6 POD growth insert: allocate size + max(size, fill_len) elements, memmove the head, fill, memmove the tail
// Leaf: ?_M_insert_overflow@?$vector@PBVCThingObject@@V?$allocator@PBVCThingObject@@@std@@@std@@IAEXPAPBVCThingObject@@ABQBV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091FFE0, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: STLport 4.6 vector<_Tp>::_M_insert_overflow (the protected POD overload, defined in the class body), spelt as its binders
//   CThingSearchTools::GetAllThingsInRoughArea<const CThingObject,...> 0x00920200 and the vector<const CThingObject*> filler 0x00959380
//   bind it (reloc_bindings); both emit it as a pick-any COMDAT of their own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Callees: malloc 0x00BFEA0E (allocator::allocate), memmove 0x00BFEAE6 (__copy_trivial, head and tail), free 0x00BFEA14 (_M_clear).
// Shape: the shared stlport/fable_containers.h vector (FABLE_RETAIL_STLP_VECTOR, FABLE_RETAIL_STLP_VECTOR_INDEX_START as the binders),
//   explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to both binders' copies (13 / 13 shared COMDATs).
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
class CThingObject;
template void std::vector<const CThingObject*>::_M_insert_overflow(const CThingObject**, const CThingObject* const&, const std::__true_type&,
                                                                   unsigned int, bool);
