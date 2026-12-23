// CCmdQueue::SetTimeAdvise() -- DirectShow BaseClasses (ctlutil.cpp, DX9 SDK): re-arms the reference-clock advise for the earliest queued command (presentation list, or the stream list offset by the run start)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?SetTimeAdvise@CCmdQueue@@IAEXXZ -- 199 bytes verified against Fable.exe 0x00CAF750
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAF750, 199 bytes (+9 int3), thiscall, plain `ret`.
// Callees: ResetEvent (IAT 0x0143FED4, the inline CAMEvent::Reset on m_evDue +0x50), CBaseList::GetI (0x00CB13A0),
// IReferenceClock::Unadvise (slot 6) / AdviseTime (slot 4) on m_pClock (+0x60).
// Layout: m_listPresentation +0x20, m_listStream +0x38 (m_Count +8 in each), m_dwAdvise +0x54, m_tCurrentAdvise +0x58,
// m_bRunning +0x64, m_StreamTimeOffset +0x68; CDeferredCommand::m_time +0x18.
// Shape: the DX9-era source tests `GetCount() > 0` and calls Get(GetHeadPosition()) (the later SDK's GetValid(pos) form
// tests the head position instead). Manifest label "CModifierGraphic_UpdatePosition" is a wrong propagation.
// Leaf: ?SetTimeAdvise@CCmdQueue@@IAEXXZ
#include "engine/CCmdQueue.h"

const REFERENCE_TIME TimeZero = 0;

// set up a timer event with the reference clock

void
CCmdQueue::SetTimeAdvise(void)
{
    // make sure we have a clock to use
    if (!m_pClock) {
        return;
    }

    // reset the event whenever we are requesting a new signal
    m_evDue.Reset();

    // time 0 is earliest
    CRefTime current;

    // find the earliest presentation time
    if (m_listPresentation.GetCount() > 0) {

        POSITION pos = m_listPresentation.GetHeadPosition();
        current = m_listPresentation.Get(pos)->GetTime();
    }

    // if we're running, check the stream times too
    if (m_bRunning) {

        CRefTime t;

        if (m_listStream.GetCount() > 0) {

            POSITION pos = m_listStream.GetHeadPosition();
            t = m_listStream.Get(pos)->GetTime();

            // add on stream time offset to get presentation time
            t += m_StreamTimeOffset;

            // is this earlier?
            if ((current == TimeZero) || (t < current)) {
                current = t;
            }
        }
    }

    // need to change?
    if ((current > TimeZero) && (current != m_tCurrentAdvise)) {
        if (m_dwAdvise) {
            m_pClock->Unadvise(m_dwAdvise);
            // reset the event whenever we are requesting a new signal
            m_evDue.Reset();
        }

        // ask for time advice - the first two params are either
        // stream time offset and stream time or
        // presentation time and 0. we always use the latter
        long hr = m_pClock->AdviseTime(
                    (REFERENCE_TIME)current,
                    TimeZero,
                    (unsigned long)(void*)m_evDue,
                    &m_dwAdvise);

        m_tCurrentAdvise = current;
    }
}
