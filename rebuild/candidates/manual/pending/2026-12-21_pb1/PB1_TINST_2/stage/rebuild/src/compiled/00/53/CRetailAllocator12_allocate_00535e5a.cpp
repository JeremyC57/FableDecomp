// Leaf: ?allocate@?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@std@@QAEPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@IPBX@Z
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?allocate@CRetailAllocator_12@@QAEPAUelement@1@KPBX@Z to ?allocate@?$allocator@
//   V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@std@@QAEPAV?$map@KVCUIS
//   tate@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@IPBX@Z, the STLport 4.6.2 member
//   spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed
//   caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s",on)

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00535E5A is.
template std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >* std::allocator<std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > >::allocate(unsigned int, void const*);
