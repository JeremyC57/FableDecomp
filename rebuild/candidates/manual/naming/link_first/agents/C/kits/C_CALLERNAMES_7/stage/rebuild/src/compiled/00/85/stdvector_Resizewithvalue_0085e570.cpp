// 0085e570 N0085e570::vector<Element>::_M_fill_insert (STLport; catalog: Resize_with_value)
// Leaf: ?_M_fill_insert@?$vector@VCMapwhoLevelInfo@NThingMap@@V?$allocator@VCMapwhoLevelInfo@NThingMap@@@std@@@std@@QAEXPAVCMapwhoLevelInfo@NThingMap@@IABV34@@Z
// Layout:85db50/85d7a0 null-check destination then construct by five wordcopies; model actual object lifetimes with placementconstruction and explicit20-byte copy.
// Layout: oracle pointer stride 20 bytes; vector offsets +0,+4,+8.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template void std::vector<TLevelInfo>::_M_fill_insert(TLevelInfo*, unsigned int, const TLevelInfo&);
