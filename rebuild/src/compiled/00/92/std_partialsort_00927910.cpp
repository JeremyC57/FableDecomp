// Retail 00927910. STLport partial sort of the shop state group's smart-pointer range.
// Flags: /Gr
// Leaf: ??$__partial_sort@PAV?$CIntelligentPointer@$$CBVCThing@@@@V1@P6I_NV1@0@Z@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@000P6I_NV1@1@Z@Z
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_AI_SPEECH_COPY_INLINE_PASS29
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> ConstThingPointer;
typedef bool (FABLE_FASTCALL* ConstThingCompare)(ConstThingPointer, ConstThingPointer);
template void FABLE_FASTCALL std::__partial_sort(ConstThingPointer*, ConstThingPointer*, ConstThingPointer*, ConstThingPointer*, ConstThingCompare);
