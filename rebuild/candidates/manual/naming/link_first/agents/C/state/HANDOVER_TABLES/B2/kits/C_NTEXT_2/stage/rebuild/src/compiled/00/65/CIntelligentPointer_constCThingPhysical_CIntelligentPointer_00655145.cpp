// CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical* pointer) -- the base, the class table of this instance, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAE@PBVCThingPhysical@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655145, 31 bytes; size-optimised TU. The class table it stores is 0x0125A294 (RTTI .?AV?$CIntelligentPointer@$$CBVCThingPhysical@@@@).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CIntelligentPointer.h"
template CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical*);
