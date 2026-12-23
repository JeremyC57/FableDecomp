// std::vector<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>::_M_insert_overflow -- STLport 4.6
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$allocator@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@2@@std@@IAEXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FC6A0, 247 bytes, `ret 0x14`.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x006FBAE0, __uninitialized_fill_n 0x006FBB30,
//   argument slot (`lea [esp+28h]`): the out-of-line tag-taking callees are same-TU noinline stand-ins that never
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (opt-ins taken from the callees retail reaches).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
template void std::vector<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > >::_M_insert_overflow(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >*, const std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >&, const std::__false_type&, unsigned int, bool);
