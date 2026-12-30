// std::vector<const CVertexShaderConstantLayout*>::resize(size_type n, const value_type& x) -- STLport 4.6: shrink by erase(begin() + n, end()) (the
//   memmove copy-down inlined), else _M_fill_insert(end(), n - size(), x) out of line
// Leaf: ?resize@?$vector@PBVCVertexShaderConstantLayout@@V?$allocator@PBVCVertexShaderConstantLayout@@@std@@@std@@QAEXIABQBVCVertexShaderConstantLayout@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098D870, 87 bytes, thiscall, `ret 8`.
// Callees: _M_fill_insert of the same vector 0x0098D000 (landed, same spelling), memmove 0x00BFEAE6.
// Identity: CShaderRenderManager calls it on VertexShaderConstantLayouts (+0x0C), which both PDBs type as CArray<const CVertexShaderConstantLayout*>.
// Shape: as the landed 0x00BEE5D0: the shared stlport/fable_containers.h resize, kept out of line and explicitly instantiated, with
//   _M_fill_insert called and not expanded.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
class CVertexShaderConstantLayout;
template void std::vector<const CVertexShaderConstantLayout*>::resize(unsigned int, const CVertexShaderConstantLayout* const&);
