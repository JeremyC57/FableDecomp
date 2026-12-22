// std::__copy_backward(first, last, result, const random_access_iterator_tag&, int*) over pair<EExpressionType, CExpressionSet::CEntry> -- counted backward copy
// Leaf: ??$__copy_backward@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@H@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086EFF0, 76 bytes, `ret 0Ch`, /Gr __fastcall.
// Identity: the landed vector<pair<EExpressionType, CExpressionSet::CEntry> >::_M_fill_insert 0x0086FD20 calls it with this spelling; the other callers,
//   __linear_insert 0x0086FA00 and __insertion_sort 0x0086FAC0, are in the sort of the same map (CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >).
// Callees: none.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?CopyBackward_SElement12_0086eff0@@YIPAUSElement12@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
template TExpressionPair* FABLE_FASTCALL std::__copy_backward<TExpressionPair*, TExpressionPair*, int>(TExpressionPair*, TExpressionPair*, TExpressionPair*, const std::random_access_iterator_tag&, int*);
