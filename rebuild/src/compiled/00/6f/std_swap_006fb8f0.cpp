// std::swap(pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >&, pair<...>&) -- swap two entries of the map of extra events through a temporary copy
// Leaf: ??$swap@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@std@@YIXAAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB8F0, 102 bytes, __fastcall (a in ecx, b in edx). Its only reference is the tail `jmp` of iter_swap 0x006FBD00.
// Identity (probable): STLport 4.6 swap over the 12-byte elements of NAnimationEvents::CManager::AnimToExtraEventsMap (CVectorMap<unsigned long, CSmallVector<CEvent, 32> >).
// Callees: CSmallVector<NAnimationEvents::CEvent, 32>::Copy 0x006FB5C0 (temporary and both assignments), operator delete[] 0x00BFEB1C (the temporary's block).
// Form: as its neighbours 0x006FB9C0 and 0x006FBAE0, on the shared headers. The body of Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE); without it the function has 92 bytes.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"

typedef std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > KeyedEvents;
namespace std {
template <class _Tp> void __fastcall swap(_Tp& __a, _Tp& __b)
{
    _Tp __tmp = __a;
    __a = __b;
    __b = __tmp;
}
template void __fastcall swap(KeyedEvents&, KeyedEvents&);
}
