// std::__push_heap(std::pair<EExpressionType,CExpressionSet::CEntry>* first, int hole, int top, std::pair<EExpressionType,CExpressionSet::CEntry> val, CKeyPairCompareLess<EExpressionType,CExpressionSet::CEntry> pred) -- percolate an expression-table entry up a max-heap ordered by expression type
// Flags: /Gr
// Leaf: ??$__push_heap@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@HU12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@HHU10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe @ 0x0086F100, 106 bytes (/O2). Called from the landed __adjust_heap @ 0x0086F450
// Form: as row 0x004CB640 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP                        // defines the convention macro of the heap members
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CExpressionSet.h"
enum EExpressionType;
template void __fastcall std::__push_heap<std::pair<EExpressionType, CExpressionSet::CEntry> *, int, std::pair<EExpressionType, CExpressionSet::CEntry>, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> >(std::pair<EExpressionType, CExpressionSet::CEntry> *, int, int, std::pair<EExpressionType, CExpressionSet::CEntry>, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry>);
