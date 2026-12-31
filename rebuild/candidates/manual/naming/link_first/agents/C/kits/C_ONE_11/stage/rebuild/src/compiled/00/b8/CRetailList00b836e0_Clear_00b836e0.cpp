// Leaf: ?clear@?$_List_base@V?$CIVCountedPointer@VCEnginePrimitiveSimulationInfo@@@@V?$allocator@V?$CIVCountedPointer@VCEnginePrimitiveSimulationInfo@@@@@std@@@std@@QAEXXZ
// std::_List_base<CIVCountedPointer<CEnginePrimitiveSimulationInfo> >::clear() -- releases every counted pointer of the list, frees the nodes and links the header node to itself
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B836E0, length 72 bytes. The destructor of CEngineSimulationManager 0x00B81CF0 calls it for its three lists.
// The body is that of stlport/fable_containers.h; the lists are members of engine/CEngineSimulationManager.h.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#include "engine/CEngineSimulationManager.h"

template void std::_List_base<CIVCountedPointer<CEnginePrimitiveSimulationInfo>, std::allocator<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > >::clear();
