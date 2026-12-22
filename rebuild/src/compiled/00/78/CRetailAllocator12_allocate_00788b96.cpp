// Leaf: ?allocate@?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@QAEPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@IPBX@Z
// Name fix (PB1, kit PB1_TINST_1): self respelt from ?allocate@CRetailAllocator_12@@QAEPAUelement@1@KPBX@Z to ?allocate@?$allocator@
//   U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@QAEPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@IPBX@Z, the STLport
//   4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which
//   the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation
//   (grade RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00788B96 is.
template std::pair<CIntelligentPointer<CThing>, long>* std::allocator<std::pair<CIntelligentPointer<CThing>, long> >::allocate(unsigned int, void const*);
