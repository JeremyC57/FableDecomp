// std::vector<CMultiStaticMeshEntryDef>::resize(unsigned int newSize) -- STLport's one-argument vector resize: grow or shrink to newSize, filling with a default-constructed CMultiStaticMeshEntryDef
// Leaf: ?resize@?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EDF0A, length 58 bytes.
// Identity (proven): (1) the landed caller CPersistContext::TransferVectorOfSubComponents<CMultiStaticMeshEntryDef> binds this address under
//   ?resize@?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@QAEXI@Z (reloc_bindings.tsv); (2) STLport 4.6 stl/_vector.h
//   `void resize(size_type __new_size) { resize(__new_size, _Tp()); }`, matching the body (a default CMultiStaticMeshEntryDef temporary,
//   vtable 0x012438A4, then the two-argument resize).
// Callees: CSubDefClassBase::CSubDefClassBase @ 0x0044C0C0 (inline CMultiStaticMeshEntryDef default ctor), std::vector<CMultiStaticMeshEntryDef>::resize(size_type, const CMultiStaticMeshEntryDef&) @ 0x004EDF44 (declared only,
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY), CResource::~CResource @ 0x009FC550.
// Shape: a size-optimised TU: `#pragma optimize("s", on)`, without it the function has 64 bytes; the temporary's inline
//   destructor chain leaves the CDefPointeeBase store and the root destructor call; `ret 4`.
// The pragma follows the includes: the deleting destructors of the two class tables that this file stores have their homes' bytes that way,
//   0x0042D9A0 (36) and 0x004EB8A1 (34).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#pragma optimize("s", on)

template void std::vector<CMultiStaticMeshEntryDef>::resize(std::vector<CMultiStaticMeshEntryDef>::size_type newSize);
