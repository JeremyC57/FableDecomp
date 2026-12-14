// Flags: /O2 /Oy /W3
// Leaf: ?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
typedef std::vector<const CThing*> Things;
template void Things::push_back(const CThing* const&);
