// std::vector<CCrimeWaitingForBribe>::resize(size_type n) -- resize(n, T()): erase the surplus or insert empty records at the end
// Leaf: ?resize@?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5210, 85 bytes, thiscall, `ret 4`. STLport 4.6 stl/_vector.h.
// Name: Ego_r.pdb; bound in reloc_bindings.tsv by its caller GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe>.
// Callees: erase(first, last) 0x007B48E0 and _M_fill_insert 0x007B4E00, both out of line; resize(n, x) and the record's constructor are expanded.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CCRIMEWAITINGFORBRIBE_DEFAULT_CTOR
#include "engine/CCrimeWaitingForBribe.h"
#include "stlport/fable_containers.h"

template void std::vector<CCrimeWaitingForBribe>::resize(unsigned int);
