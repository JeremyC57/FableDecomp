// std::vector<const CTexture*>::resize(size_type n, const value_type& x) -- STLport 4.6: shrink by erase(begin() + n, end()) (the
//   memmove copy-down inlined), else _M_fill_insert(end(), n - size(), x) out of line
// Leaf: ?resize@?$vector@PBVCTexture@@V?$allocator@PBVCTexture@@@std@@@std@@QAEXIABQBVCTexture@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE5D0, 87 bytes, thiscall, `ret 8`.
// Callees: vector<const CTexture*>::_M_fill_insert 0x00BEDEC0 (landed, same spelling), memmove 0x00BFEAE6.
// Identity: STLport 4.6 vector<_Tp>::resize(n, x), spelt as its binder CEnginePrimitiveManagerMeshBase::GetOverlaidTextures 0x00BEC950
//   binds it (reloc_bindings) and emits it as a pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_containers.h resize with FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE (STLport's own body, kept out of
//   line) and FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY (_M_fill_insert called, not expanded, as retail), explicitly instantiated:
//   this row's pick-any home, comdat_cmp IDENTICAL to the binder's copy (11 / 11 shared COMDATs).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
class CTexture;
template void std::vector<const CTexture*>::resize(unsigned int, const CTexture* const&);