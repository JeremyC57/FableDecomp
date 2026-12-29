// public: void __thiscall std::vector<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long>>>::push_back(std::pair<CIntelligentPointer<CThing>, long> const &)
// Leaf: ?push_back@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAEXABU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789515.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_SPEED_DELETE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#pragma optimize("s",on)
template void std::vector<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::push_back(std::pair<CIntelligentPointer<CThing>, long> const &);
