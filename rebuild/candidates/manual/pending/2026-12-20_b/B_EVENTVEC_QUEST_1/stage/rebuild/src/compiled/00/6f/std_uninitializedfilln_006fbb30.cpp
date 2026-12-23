// std::__uninitialized_fill_n for std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > -- STLport 4.6
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@IU12@@std@@YIPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FBB30, 63 bytes, `ret 8` (/Gr).
// Callees: CSmallVector::Copy 0x006FB5C0 (the copy constructor's body).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >* __fastcall std::__uninitialized_fill_n(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, unsigned int, const std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >&, const std::__false_type&);
