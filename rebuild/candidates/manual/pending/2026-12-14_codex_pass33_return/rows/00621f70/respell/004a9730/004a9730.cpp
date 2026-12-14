// Flags: /O2 /Oy /W3
// Leaf: ??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
template CIntelligentPointer<CThing>::CIntelligentPointer(const CIntelligentPointer<CThing>&);
