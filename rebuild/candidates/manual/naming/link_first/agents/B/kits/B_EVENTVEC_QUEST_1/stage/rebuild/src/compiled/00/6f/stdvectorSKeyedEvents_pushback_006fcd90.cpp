// std::vector<SKeyedEvents>::push_back(const SKeyedEvents& x) -- construct at finish, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$allocator@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@2@@std@@QAEXABU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCD90, 82 bytes, `ret 4`.
// Label correction: catalog "AnimEventVector_PushBack" -> STLport vector<pair<unsigned long, CSmallVector<CEvent,32> >
//   >::push_back.
// Callees: CSmallVector::Copy 0x006FB5C0, _M_insert_overflow 0x006FC6A0 (same-TU noinline STAND-IN body so the empty
//   tag shares x's slot).
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
typedef std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > Pair;
template void std::vector<Pair>::push_back(const Pair&);
