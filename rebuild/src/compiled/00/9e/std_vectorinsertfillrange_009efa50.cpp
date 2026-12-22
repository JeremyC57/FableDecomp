// std::vector<CGenericVar >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@IAEXPAVCGenericVar@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3
// Layout: vector pointers +0,+4,+8; element stride and constructor fields from retail call and copy sequence.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
template void std::vector<CGenericVar >::_M_insert_overflow(CGenericVar*, const CGenericVar&, const std::__false_type&, unsigned int, bool);
