// Leaf: ??$__pop_heap@PAV?$CIntelligentPointer@$$CBVCThing@@@@V1@P6I_NV1@0@ZH@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@00V1@P6I_N11@ZPAH@Z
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
class CThing;
typedef CIntelligentPointer<const CThing> ConstThingPointer;
typedef bool (FABLE_FASTCALL* ConstThingCompare)(ConstThingPointer, ConstThingPointer);
template void FABLE_FASTCALL std::__pop_heap(ConstThingPointer*,ConstThingPointer*,ConstThingPointer*,ConstThingPointer,ConstThingCompare,int*);
