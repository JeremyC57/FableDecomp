// std::__uninitialized_copy for std::pair<EExpressionType, CExpressionSet::CEntry> -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00673CF0, length 53 bytes, `ret 8`.
// Callers: 0x00674400 (vector assign).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
template std::pair<EExpressionType, CExpressionSet::CEntry>* __fastcall std::__uninitialized_copy(const std::pair<EExpressionType, CExpressionSet::CEntry>*, const std::pair<EExpressionType, CExpressionSet::CEntry>*, std::pair<EExpressionType, CExpressionSet::CEntry>*, const std::__false_type&);
