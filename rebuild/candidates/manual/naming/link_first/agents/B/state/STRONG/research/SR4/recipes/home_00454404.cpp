// Leaf: ??$__destroy_aux@PAU?$pair@KVCAnimationEntry@@@std@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU__false_type@0@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template void __fastcall std::__destroy_aux<CEntryPair*>(CEntryPair*, CEntryPair*, const std::__false_type&);
