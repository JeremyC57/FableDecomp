// std::vector<CDefinitionManager::CInstantiatedDefInfo*>::resize(size_type n, const value_type& x) -- STLport 4.6: shrink by
//   erase(begin() + n, end()), else insert(end(), n - size(), x) (the _M_fill_insert chain called out of line)
// Leaf: ?resize@?$vector@PAVCInstantiatedDefInfo@CDefinitionManager@@V?$allocator@PAVCInstantiatedDefInfo@CDefinitionManager@@@std@@@std@@QAEXIABQAVCInstantiatedDefInfo@CDefinitionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B70D0, 87 bytes, thiscall, `ret 8`.
// Identity: STLport 4.6 vector<_Tp>::resize(n, x), spelt as its binder CDefinitionManager::LoadBinaryDefinitions 0x009AFB90 binds it
//   (reloc_bindings) and emits it as a pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_containers.h vector under the binder's STLport opt-ins (its resize/insert chain
//   FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22), with engine/CDefinitionManager.h's nested-record declaration opt-in
//   FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL (as row 0x009B4BD0), explicitly instantiated: this row's pick-any home,
//   comdat_cmp IDENTICAL to the binder's copy (7 / 7 shared COMDATs).
#define FABLE_RETAIL_STLP_DEFINITION_STREAM_BYTE_COPIES
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_STLP_DEFLOAD_CALLED
#define FABLE_RETAIL_STLP_ANIMATION_BYTE_VECTOR_OWNERS
#define FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL
#include "engine/CDefinitionManager.h"
#include "stlport/fable_containers.h"
template void std::vector<CDefinitionManager::CInstantiatedDefInfo*>::resize(unsigned int, CDefinitionManager::CInstantiatedDefInfo* const&);