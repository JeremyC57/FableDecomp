// Leaf: ??$__copy_backward@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@H@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template CEntryPair* __fastcall std::__copy_backward<CEntryPair*, CEntryPair*, int>(CEntryPair*, CEntryPair*, CEntryPair*, const std::random_access_iterator_tag&, int*);
