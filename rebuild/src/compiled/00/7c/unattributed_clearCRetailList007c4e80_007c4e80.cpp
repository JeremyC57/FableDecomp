// public: void __thiscall std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase>>>::clear(void)
// Leaf: ?clear@?$_List_base@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C4E80, oracle length 58 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;

template void std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >::clear();
