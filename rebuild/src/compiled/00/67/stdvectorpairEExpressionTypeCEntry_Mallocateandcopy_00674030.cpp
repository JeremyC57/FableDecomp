// std::vector<std::pair<EExpressionType, CExpressionSet::CEntry> >::_M_allocate_and_copy(n, first, last) -- STLport 4.6 _vector.h: allocate n elements (none for zero), copy-construct [first, last) into them, return the block
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@@?$vector@U?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@V?$allocator@U?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@@2@@std@@IAEPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@1@IPBU21@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00674030, 86 bytes, thiscall `ret 0Ch`.
// Identity (proven): its one caller is operator= 0x00674400 of the entry vector of CExpressionSet::Expressions, a CVectorMap<EExpressionType, CExpressionSet::CEntry> (Ego_r.pdb); 12-byte elements.
// Callees: malloc 0x00BFEA0E.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CExpressionSet.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
template std::pair<EExpressionType, CExpressionSet::CEntry> * std::vector<std::pair<EExpressionType, CExpressionSet::CEntry>, std::allocator<std::pair<EExpressionType, CExpressionSet::CEntry> > >::_M_allocate_and_copy<std::pair<EExpressionType, CExpressionSet::CEntry> const *>(unsigned int, std::pair<EExpressionType, CExpressionSet::CEntry> const *, std::pair<EExpressionType, CExpressionSet::CEntry> const *);
