// Leaf: ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@PBVCThing@@@Z
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(const CThing*);
