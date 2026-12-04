// Leaf: ??$__make_heap@PAV?$CIntelligentPointer@$$CBVCThing@@@@P6I_NV1@0@ZV1@H@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@0P6I_NV1@1@Z0PAH@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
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
template void FABLE_FASTCALL std::__make_heap(ConstThingPointer*,ConstThingPointer*,ConstThingCompare,ConstThingPointer*,int*);
