// Leaf: ??1?$list@V?$CIVCountedPointer@VCEnginePrimitiveSimulationInfo@@@@V?$allocator@V?$CIVCountedPointer@VCEnginePrimitiveSimulationInfo@@@@@std@@@std@@QAE@XZ
// std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> >::~list() -- STLport list destructor: clear the nodes (_List_base::clear 0x00B836E0), then free the sentinel node
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B83950, 25 bytes. The same code stands at 0x00B83820 (~_List_base).
// Element type: the three lists of CEngineSimulationManager (Ego_r.pdb: FullUpdateOnlySimulationInfoList, AlwaysUpdateSimulationInfoList, PausedSimulationInfoList); its
// destructor 0x00B81CF0 calls the same clear.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointer.h"
class CEnginePrimitiveSimulationInfo;

template std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo>, std::allocator<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > >::~list();
