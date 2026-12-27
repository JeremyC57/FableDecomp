// std::vector<CGenericVar>::push_back(const CGenericVar&) -- appends a copy of a generic variable
// Leaf: ?push_back@?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@QAEXABVCGenericVar@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EFDF0, 113 bytes. The copy writes the class table 0x0129C3E4.
// Callees: CCharString's copy constructor 0x0099EC30, _M_insert_overflow 0x009EFA50 when the vector is full.
// The file makes the function by an explicit instantiation, as the landed rows of its neighbours 0x009EFA50, 0x009EE0A0 and 0x009EE100 do.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
template void std::vector<CGenericVar>::push_back(const CGenericVar&);
