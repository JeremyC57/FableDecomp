// std::__copy for std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > -- STLport 4.6
// Leaf: ??$__copy@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@PAU12@H@std@@YIPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FBC50, length 105 bytes.
// Callees: CSmallVector<NAnimationEvents::CEvent,32>::Copy(const CSmallVector&) @ 0x006FB5C0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >* __fastcall std::__copy(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, const std::random_access_iterator_tag&, int*);
