// public: __thiscall std::vector<CIntelligentPointer<CThingObject>, std::allocator<CIntelligentPointer<CThingObject>>>::~vector<CIntelligentPointer<CThingObject>, std::allocator<CIntelligentPointer<CThingObject>>>(void)
// Leaf: ??1?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B9830.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
template std::vector<CIntelligentPointer<CThingObject>, std::allocator<CIntelligentPointer<CThingObject> > >::~vector();
