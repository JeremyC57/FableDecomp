// std::vector<unsigned __int64>::resize(size_type n, const value_type& x) -- shrink by erase(begin() + n, end()), else insert(end(), n - size(), x)
// Leaf: ?resize@?$vector@_KV?$allocator@_K@std@@@std@@QAEXIAB_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618EF0, 87 bytes, thiscall `ret 8`.
// Identity: CPersistContext_TransferableVector<unsigned __int64>::Resize 0x00618FD0 calls it with this spelling; its callers resize(n) 0x00618F80 and
//   GFSerialiseVectorBinaryIn 0x00619130 (PDB names) and its callee _M_fill_insert 0x00617FD0 have the same element type. In no PDB name set (DESCRIPTIVE).
// Callees: memmove 0x00BFEAE6, _M_fill_insert 0x00617FD0.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?Resize_CRetailVector_00618ef0@CRetailVector_00618ef0@@QAEXKABUSElement8@@@Z.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
namespace std {
template void vector<unsigned __int64>::resize(size_type,const value_type&);
}
