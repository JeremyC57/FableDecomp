// std::vector<CIntelligentPointer<CThing> >::erase(first, last) -- moves the tail down onto first, destroys what is left over and returns first
// Leaf: ?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x004AC0F0, 77 bytes.
// Element type: CTCHeroCentre::GetQuestCards(vector<CIntelligentPointer<CThing> >&) 0x0077DBC0 clears its result with it (Ego_r.pdb).
// Callees: std::__copy 0x004AA610 (its body is in sight: Fable.exe puts the empty tag into the slot of the parameter first), the virtual destructor.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
template CIntelligentPointer<CThing>* std::vector<CIntelligentPointer<CThing> >::erase(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*);
