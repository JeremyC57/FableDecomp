// CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::Insert(const EAnimComponent& key, const CIVCountedPointer<CAnimComponentBase>& value) -- push the (key, value) pair and mark the map dirty
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E3620.
// Leaf: ?Insert@?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@QAEXABW4EAnimComponent@@ABV?$CIVCountedPointer@VCAnimComponentBase@@@@@Z
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CAnimationEntry.h"
template void CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::Insert(const EAnimComponent&, const CIVCountedPointer<CAnimComponentBase>&);
