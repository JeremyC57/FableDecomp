// std::for_each(const NAnimationEvents::CEvent* first, const NAnimationEvents::CEvent* last, NAnimationEvents::CGetEventsFilteredByTime f) -- appends every animation event whose time lies in [start, end) to a CSmallVector
// Leaf: ??$for_each@PBVCEvent@NAnimationEvents@@VCGetEventsFilteredByTime@2@@std@@YI?AVCGetEventsFilteredByTime@NAnimationEvents@@PBVCEvent@2@0V12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB640, 117 bytes, `ret 10h`. Caller: CManager::GetExtraEventsBetweenTimes 0x006F961A.
// Callee: CSmallVector<NAnimationEvents::CEvent,32>::resize(long, const CEvent&) @ 0x006FADE0 (manifest).
// SGI/STLport `for_each` (`for (; first != last; ++first) f(*first); return f;`), compiled /Gr in retail so it is `__fastcall` here: the functor is returned through the hidden pointer (ecx), a pointer `first` rides in edx, the rest on the stack.
// Shape: `push_back(ev)` is `resize(size + 1)` + `back() = ev`; the never-written `CEvent()` default-argument temporary is homed
// over the LIVE functor slot (`lea eax,[esp+18h]`) only when resize has a same-TU noinline body that just READS the fill through
// its const reference (declared-only, VC7.1 gives the temporary its own 8-byte frame: `sub esp,8`): the real body of 0x006FADE0, from
// engine/CSmallVector.h (was a stand-in loop here).
namespace std {
template <class InputIter, class Function>
Function __fastcall for_each(InputIter first, InputIter last, Function f)
{
    for ( ; first != last; ++first)
        f(*first);
    return f;
}
}
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE_PUSH_BACK
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
namespace NAnimationEvents {
class CGetEventsFilteredByTime {
public:
    float m_startTime;                            // +0x00
    float m_endTime;                              // +0x04
    CSmallVector<CEvent, 32>* m_pEvents;          // +0x08
    CGetEventsFilteredByTime(float start, float end, CSmallVector<CEvent, 32>* events)
        : m_startTime(start), m_endTime(end), m_pEvents(events) {}
    void operator()(const CEvent& ev)
    {
        if (ev.Time >= m_startTime && ev.Time < m_endTime)
            m_pEvents->push_back(ev);
    }
};
}
template NAnimationEvents::CGetEventsFilteredByTime __fastcall std::for_each(const NAnimationEvents::CEvent*, const NAnimationEvents::CEvent*, NAnimationEvents::CGetEventsFilteredByTime);
