// std::vector<CArray<long> >::insert(iterator, size_type, const T&) -- STLport 4.6 _vector.h: forwards to _M_fill_insert 0x00AFE7C0
// Leaf: ?insert@?$vector@V?$CArray@J@@V?$allocator@V?$CArray@J@@@std@@@std@@QAEXPAV?$CArray@J@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AFE900; unreferenced in retail (no call, no data).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
template void std::vector<CArray<long> >::insert(
    iterator, size_type, const CArray<long>&);
