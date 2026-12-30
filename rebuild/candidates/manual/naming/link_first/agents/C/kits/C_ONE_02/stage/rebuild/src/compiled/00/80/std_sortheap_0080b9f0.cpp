// std::sort_heap(NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last, CThingCompare_BestForTargeting2 comp) -- order a heap of target points by repeatedly popping the best to the back
// Leaf: ??$sort_heap@PAVCTargetPoint@NPlayerTargeting@@VCThingCompare_BestForTargeting2@@@std@@YIXPAVCTargetPoint@NPlayerTargeting@@0VCThingCompare_BestForTargeting2@@@Z
// Retail: Fable.exe @ 0x0080B9F0, 191 bytes of code (/O2). Callee: STLport __pop_heap_aux<CTargetPoint*,
// Form: as row 0x00927810 (the same template function), shared headers.
// Flags: /Gr
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_AI_SPEECH_COPY_INLINE_PASS29
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCompare_BestForTargeting2.h"
namespace NPlayerTargeting { class CTargetPoint; }
template void __fastcall std::sort_heap<NPlayerTargeting::CTargetPoint *, CThingCompare_BestForTargeting2>(NPlayerTargeting::CTargetPoint *, NPlayerTargeting::CTargetPoint *, CThingCompare_BestForTargeting2);
