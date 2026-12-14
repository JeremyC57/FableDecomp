// Leaf: ??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
class CThingPhysical;

template CIntelligentPointer<const CThingPhysical>&
CIntelligentPointer<const CThingPhysical>::operator=(const CIntelligentPointer<const CThingPhysical>&);
