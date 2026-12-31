// std::__uninitialized_copy(first, last, result, __false_type) for pair<EExpressionType, CExpressionSet::CEntry> -- STLport 4.6: copy-construct the 12-byte elements
// Leaf: ??$__uninitialized_copy@PBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00673CF0, 53 bytes.
// Caller: vector::operator= 0x00674400.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TEntry;
template TEntry* FABLE_FASTCALL std::__uninitialized_copy<const TEntry*, TEntry*>(const TEntry*, const TEntry*, TEntry*, const std::__false_type&);
