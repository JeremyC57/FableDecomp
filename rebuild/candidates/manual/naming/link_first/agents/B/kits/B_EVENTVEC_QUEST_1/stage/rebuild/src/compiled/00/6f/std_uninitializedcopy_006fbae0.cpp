// std::__uninitialized_copy for std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@PAU12@@std@@YIPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FBAE0, length 67 bytes, `ret 8`.
// Callers: 0x006FBB30 (fill), 0x006FC2D0 / 0x006FC6A0 (reallocation), 0x006FC7A0 / 0x006FC950 (insert).
// Callees: CSmallVector<NAnimationEvents::CEvent,32>::Copy @ 0x006FB5C0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >* __fastcall std::__uninitialized_copy(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, const std::__false_type&);
