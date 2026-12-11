// Leaf: ?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z
// Flags: none
// Inline-budget: the range erase at 004AC0F0 calls the native __copy at 004AA610.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

class CThing;
typedef CIntelligentPointer<CThing> ThingPointer;
template ThingPointer* std::vector<ThingPointer>::erase(ThingPointer*,ThingPointer*);
