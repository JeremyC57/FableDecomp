// std::_Construct(CCardPositionsDef*, const CCardPositionsDef&) -- placement copy of a card-positions def
// Leaf: ??$_Construct@VCCardPositionsDef@@V1@@std@@YIXPAVCCardPositionsDef@@ABV1@@Z
// probe (wfn1 WN1A): the row ported onto engine/CCardPositionsDef.h + STLport's __fastcall _Construct
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CCardPositionsDef.h"
template void __fastcall std::_Construct(CCardPositionsDef* p, const CCardPositionsDef& v);
