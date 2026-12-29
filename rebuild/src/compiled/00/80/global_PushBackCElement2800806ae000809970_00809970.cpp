// std::vector<NPlayerTargeting::CTargetPoint>::push_back(const NPlayerTargeting::CTargetPoint&) -- constructs at the finish, or calls _M_insert_overflow when there is no room
// Leaf: ?push_back@?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@QAEXABVCTargetPoint@NPlayerTargeting@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00809970, length 59 bytes.
// Callees: CTargetPoint's copy constructor 0x00806AE0, _M_insert_overflow 0x008092D0 (its true-type tag lies in the dead argument slot).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
template void std::vector<NPlayerTargeting::CTargetPoint>::push_back(const NPlayerTargeting::CTargetPoint&);
