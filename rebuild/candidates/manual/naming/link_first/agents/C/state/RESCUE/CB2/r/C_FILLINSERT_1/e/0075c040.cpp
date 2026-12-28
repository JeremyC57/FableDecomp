// std::vector<C3DVector>::resize(size_type n, const value_type& x) -- shorter: erase the tail; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075C040, 87 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// Callees: __copy 0x0074CA20 (__fastcall; from the expanded erase) and _M_fill_insert 0x0075BB00, both out of line.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

template void std::vector<C3DVector>::resize(unsigned int, const C3DVector&);
