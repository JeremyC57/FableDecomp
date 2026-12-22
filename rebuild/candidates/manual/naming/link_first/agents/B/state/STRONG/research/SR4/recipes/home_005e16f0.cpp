// Leaf: ??$__uninitialized_copy@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABU__false_type@0@@Z
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template CEntryPair* __fastcall std::__uninitialized_copy<CEntryPair*, CEntryPair*>(CEntryPair*, CEntryPair*, CEntryPair*, const std::__false_type&);
