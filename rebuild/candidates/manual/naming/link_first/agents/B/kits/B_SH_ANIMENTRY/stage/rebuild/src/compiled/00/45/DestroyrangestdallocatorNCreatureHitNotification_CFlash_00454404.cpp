// std::__destroy_aux<std::pair<unsigned long, CAnimationEntry>*>(first, last, const __false_type&) (first labelled _Destroy_range<allocator<NCreatureHitNotification::CFlash> >, a propagated name)
// Leaf: ??$__destroy_aux@PAU?$pair@KVCAnimationEntry@@@std@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU__false_type@0@@Z
// Retail 0x005bbf80: loop over [first,last) stride 0x14, call element
// dtor helper(this, 0), ret 4.
// B_SH_ANIMENTRY (2026-12-22): renamed to std::__destroy_aux<pair<unsigned long, CAnimationEntry>*> and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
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
