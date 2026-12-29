// std::list<CWitnessesSearchingDeed>::push_back(const CWitnessesSearchingDeed& value) -- STLport 4.6
// Leaf: ?push_back@?$list@VCWitnessesSearchingDeed@@V?$allocator@VCWitnessesSearchingDeed@@@std@@@std@@QAEXABVCWitnessesSearchingDeed@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C91E0, `ret 4`. Callees: malloc 0x00BFEA0E (0x24 bytes), the copy constructor of the deed 0x006C5460.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CWITNESSESSEARCHINGDEED_COPY_DECL
#include "stlport/fable_containers.h"
#include "engine/CWitnessesSearchingDeed.h"
template void std::list<CWitnessesSearchingDeed>::push_back(const CWitnessesSearchingDeed&);
