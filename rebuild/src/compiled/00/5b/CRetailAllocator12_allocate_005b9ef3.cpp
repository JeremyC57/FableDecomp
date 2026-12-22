// Leaf: ?allocate@?$allocator@V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@std@@QAEPAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@2@IPBX@Z
// Name fix (PB1, kit PB1_TINST_1): self respelt from ?allocate@CRetailAllocator_12@@QAEPAUelement@1@KPBX@Z to ?allocate@?$allocator@
//   V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@std@@QAEPAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@
//   @2@@2@IPBX@Z, the STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address;
//   descriptive_names line), which the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted
//   by an explicit instantiation (grade RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#include "stlport/fable_containers.h"
#pragma optimize("s",on)

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x005B9EF3 is.
template std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > >* std::allocator<std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > > >::allocate(unsigned int, void const*);
