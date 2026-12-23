// std::vector<CThingTypeInfo>::_M_fill_insert(position, n, x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCThingTypeInfo@@V?$allocator@VCThingTypeInfo@@@std@@@std@@QAEXPAVCThingTypeInfo@@IABV3@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B9D0, 333 bytes, thiscall `ret 0Ch`.
// Identity (proven): called by resize 0x0052BEA0 of vector<CThingTypeInfo>, the vector at +0x3C of CThingManager (Ego_r.pdb).
// Callees: CCharString copy constructor 0x0099EC30 and destructor 0x0099EAE0, __uninitialized_copy 0x00527BB0, __copy_backward 0x00526FE0, __uninitialized_fill_n 0x00526E40, fill 0x00527C10, _M_insert_overflow 0x0052B3D0.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CThingTypeInfo.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template void std::vector<CThingTypeInfo, std::allocator<CThingTypeInfo> >::_M_fill_insert(CThingTypeInfo *, unsigned int, CThingTypeInfo const &);
