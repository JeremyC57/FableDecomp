// std::vector<int>::_M_fill_insert(pointer position, size_type n, const value_type& x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@HV?$allocator@H@std@@@std@@QAEXPAHIABH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005686C0, 276 bytes, thiscall `ret 0Ch`.
// Identity (proven): its caller is vector<int>::resize 0x005697C0, reached from CPersistContext_TransferableVector<int>::Resize 0x00569AF0 (vtable 0x0124C5CC, RTTI name in Fable.exe).
// Callees: memmove 0x00BFEAE6 (the POD copies), fill<int*, int> 0x00565A70, _M_insert_overflow 0x00568150.
// Form: explicit instantiation of the member of stlport/fable_containers.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "stlport/fable_containers.h"
template void std::vector<int>::_M_fill_insert(int*, unsigned int, const int&);
