// Leaf: ??$__adjust_heap@PAV?$CIntelligentPointer@$$CBVCThing@@@@HV1@P6I_NV1@0@Z@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@HHV1@P6I_N11@Z@Z
// Flags: /Gr
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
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
namespace std { template<> void FABLE_FASTCALL __push_heap(ConstThingPointer*,int,int,ConstThingPointer,ConstThingCompare); }
template void FABLE_FASTCALL std::__adjust_heap(ConstThingPointer*,int,int,ConstThingPointer,ConstThingCompare);
