// std::vector<float>::resize(size_type n, const value_type& x) -- shorter: erase the tail; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442770, 87 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// The element is float: the fill insert it calls is that of vector<float>, and so is every vector its callers resize with it (CPlayerGui's button
//   alphas in 0x0043B570, CFrameRateSmoother::Times in 0x0049BA70, GFSerialiseVectorBinaryIn<float> 0x00464D23, ...).
// Callees: _M_fill_insert 0x00441020, out of line; memmove 0x00BFEAE6, from the expanded erase.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"

template void std::vector<float>::resize(unsigned int, const float&);
