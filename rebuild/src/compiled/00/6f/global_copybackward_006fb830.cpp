// std::__copy_backward for std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > -- STLport 4.6
// Leaf: ??$__copy_backward@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@PAU12@H@std@@YIPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FB830, length 101 bytes (cut 112 with padding), `ret 0Ch` (result, the iterator-tag reference and the
// Callee: CSmallVector<NAnimationEvents::CEvent,32>::Copy @ 0x006FB5C0 (thiscall, `ret 4`: free, reallocate, copy 8-byte events).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >* __fastcall std::__copy_backward(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, const std::random_access_iterator_tag&, int*);
