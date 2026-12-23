// std::vector<C3DVector>::_M_fill_insert(position, n, x) -- STLport fill insert: n copies of x go in at position, inside the spare room or through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@IABV3@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075BB00, 311 bytes, thiscall, `ret 0Ch`.
// Identity: STLport 4.6 stl/_vector.c, a protected member. Called by the vector's resize 0x0075C040.
// Callees: __uninitialized_copy 0x0066DDF0, __copy_backward 0x0075B5B0, fill 0x0075B430 and uninitialized_fill_n 0x0075B470, all
//   __fastcall (the unit is /Gr); _M_insert_overflow 0x0066E370.
// Text: the shared STLport header. FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE gives the member its protected access.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"

template void std::vector<C3DVector>::_M_fill_insert(C3DVector*, unsigned int, const C3DVector&);
