// Leaf: ??$__unguarded_partition@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template Entry* __fastcall std::__unguarded_partition(Entry*, Entry*, Entry, Compare);
