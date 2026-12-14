// Leaf: ??$__make_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@U12@H@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@0PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__make_heap(Entry*, Entry*, Compare, Entry*, int*);
