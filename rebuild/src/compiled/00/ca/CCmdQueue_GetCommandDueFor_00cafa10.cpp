// CCmdQueue::GetCommandDueFor(REFERENCE_TIME, CDeferredCommand**) -- DirectShow BaseClasses ctlutil.cpp: under the lock return the first presentation-time command already due (AddRef'd), else the first stream-time command due by rtStream (AddRef'd), else while running a presentation command due by rtStream + m_StreamTimeOffset; VFW_E_NOT_FOUND otherwise
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?GetCommandDueFor@CCmdQueue@@UAEJ_JPAPAVCDeferredCommand@@@Z -- 395 bytes verified against Fable.exe 0x00CAFA10
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAFA10, 395 bytes, thiscall `ret 0Ch`, /EHsc frame (the CAutoLock is EH state 0).
// Identity: DirectShow BaseClasses ctlutil.cpp CCmdQueue::GetCommandDueFor: the CCmdQueue layout of the landed rows (m_Lock +0x08,
//   m_listPresentation +0x20, m_listStream +0x38, m_pClock +0x60, m_bRunning +0x64, m_StreamTimeOffset +0x68), the inlined CheckTime
//   (IReferenceClock::GetTime, slot 3) and VFW_E_NOT_FOUND 0x80040216 are the SDK text, including the SDK's `pPresent->AddRef()` in
//   the stream branch (retail 0x00CAFB03 AddRefs edi = the presentation head) and no AddRef in the running branch. It sits between
//   CCmdQueue::GetDueCommand 0x00CAF8F0 and CPosPassThru::QueryInterface 0x00CAFC40; nothing references it (novtable strmbase
//   class, objects linked whole). The catalog's "CEditControlCentre::FindTrackNodeInTimeRange" is wrong.
// Callees: Enter/LeaveCriticalSection (IAT 0x0143FE0C / 0x0143FE10), CBaseList::GetI 0x00CB13A0.
// Leaf: ?GetCommandDueFor@CCmdQueue@@UAEJ_JPAPAVCDeferredCommand@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_CCMDQUEUE_CHECKTIME
#include "engine/CCmdQueue.h"

#define VFW_E_NOT_FOUND ((long)0x80040216L)

long CCmdQueue::GetCommandDueFor(REFERENCE_TIME rtStream, CDeferredCommand** ppCmd)
{
    CAutoLock lock(&m_Lock);

    CRefTime tStream(rtStream);

    // find earliest stream and presentation time commands
    CDeferredCommand* pStream = 0;
    if (m_listStream.GetCount() > 0) {
        POSITION pos = m_listStream.GetHeadPosition();
        pStream = m_listStream.Get(pos);
    }
    CDeferredCommand* pPresent = 0;
    if (m_listPresentation.GetCount() > 0) {
        POSITION pos = m_listPresentation.GetHeadPosition();
        pPresent = m_listPresentation.Get(pos);
    }

    // is there a presentation time that has passed already
    if (pPresent && CheckTime(pPresent->GetTime(), 0)) {
        pPresent->AddRef();
        *ppCmd = pPresent;
        return S_OK;
    }

    // is there a stream time command due before this stream time
    if (pStream && (pStream->GetTime() <= tStream)) {
        pPresent->AddRef();                      // sic: ctlutil.cpp AddRefs the presentation command here (retail 0x00CAFB03)
        *ppCmd = pStream;
        return S_OK;
    }

    // if we are running, we can map presentation times to
    // stream time. In this case, is there a presentation time command
    // that will be due before this stream time is presented?
    if (m_bRunning && pPresent) {

        // this stream time will appear at...
        tStream += m_StreamTimeOffset;

        // due before that?
        if (pPresent->GetTime() <= tStream) {
            *ppCmd = pPresent;
            return S_OK;
        }
    }

    // no commands due yet
    return VFW_E_NOT_FOUND;
}
