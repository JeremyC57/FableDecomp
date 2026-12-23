// std::__destroy_aux for std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB8A0, 47 bytes, `ret 4` (/Gr).
// Callees: operator delete[] 0x00BFEB1C.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template void __fastcall std::__destroy_aux(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, const std::__false_type&);
