// std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry> >::_M_fill_insert(position, n, x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$allocator@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@2@@std@@QAEXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@2@IABU32@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00759290, 294 bytes, thiscall `ret 0Ch`.
// Identity (proven): reached from insert 0x00759520 and from 0x00759648 of the entry vector of a CVectorMap<EBodyLocation, CWoundMorphs::CEntry> (Ego_r.pdb); 44-byte elements.
// Callees: __uninitialized_copy 0x007586E0, __copy_backward_ptrs 0x007587A0, fill 0x00758220, uninitialized_fill_n 0x007587E0, _M_insert_overflow 0x00759190.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CWoundMorphs.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template void std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry>, std::allocator<std::pair<EBodyLocation, CWoundMorphs::CEntry> > >::_M_fill_insert(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, unsigned int, std::pair<EBodyLocation, CWoundMorphs::CEntry> const &);
