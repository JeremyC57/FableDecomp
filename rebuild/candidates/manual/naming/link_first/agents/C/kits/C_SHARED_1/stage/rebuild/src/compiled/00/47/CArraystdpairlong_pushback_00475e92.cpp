// std::vector<C2DVector>::resize(size_type n, const C2DVector& x) -- erase the tail, or insert the missing elements
// Leaf: ?resize@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXIABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00475E92, thiscall, `ret 8`.
// Identity: called by GFSerialiseVectorBinaryIn<C2DVector> 0x00475DFA and by 0x00AE7B10.
// Callees: erase(first, last) 0x00440E00, _M_fill_insert 0x00475ED0.
#pragma optimize("s", on)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"

template void std::vector<C2DVector>::resize(size_type, const C2DVector&);
