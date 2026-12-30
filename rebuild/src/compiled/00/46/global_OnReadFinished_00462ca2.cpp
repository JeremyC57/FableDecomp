// std::vector<CBrainBehaviour>::_M_clear() -- the member of the shared STLport vector, instantiated here.
// Leaf: ?_M_clear@?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462CA2: if the start pointer is not null it is given to free; CBrainBehaviour has no destructor to run.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBrainBehaviour.h"

template void std::vector<CBrainBehaviour, std::allocator<CBrainBehaviour> >::_M_clear();
