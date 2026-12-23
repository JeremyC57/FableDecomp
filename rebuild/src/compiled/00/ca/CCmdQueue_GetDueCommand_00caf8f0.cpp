// CCmdQueue::GetDueCommand(CDeferredCommand**, long) -- DirectShow BaseClasses ctlutil.cpp: loop: under the lock pick the earliest command (presentation list head, or the stream list head offset by m_StreamTimeOffset while running), AddRef and return it when CheckTime says it is due, else wait on m_evDue (E_ABORT on timeout)
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?GetDueCommand@CCmdQueue@@UAEJPAPAVCDeferredCommand@@J@Z -- 276 bytes verified against Fable.exe 0x00CAF8F0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAF8F0, 276 bytes (+ int3 padding), thiscall `ret 8`; /EHsc frame (the CAutoLock is EH state
//   0); CBaseList::GetI 0x00CB13A0 fetches each list head's object, CCmdQueue::CheckTime 0x00CAE170 is called (also from
//   GetCommandDueFor 0x00CAED13), the AddRef is the IDeferredCommand sub-object's (+0x0c, slot 1).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 449 "0xCAF8F0 file 'PeekNextConnectedTrackNode' = CCmdQueue::GetDueCommand"):
//   the landed NativeDeferredCommandQueue row already reproduces ctlutil.cpp's body; this names it. CDeferredCommand:
//   m_time +0x18, m_bStream +0x30 (after CUnknown, the IDeferredCommand vptr +0x0c, m_pQueue +0x10, m_pUnk +0x14).
//   ctlutil.h's CCmdQueue layout: the vfptr slot is padded to the class's 8-byte alignment (CRefTime members), so m_Lock is
//   +0x08 (InitializeCriticalSection), m_listPresentation +0x20 and m_listStream +0x38 (CBaseList ctor 0x00CB12E0, NAME()
//   = NULL in release), m_evDue +0x50 (CAMEvent(TRUE) 0x00CB0190, manual reset), m_dwAdvise +0x54, m_tCurrentAdvise +0x58,
//   m_pClock +0x60, m_bRunning +0x64, m_StreamTimeOffset +0x68 (0x70 bytes). Neither the constructor nor the landed
//   destructor 0x00CAF580 stores a vptr and nothing references these three functions (strmbase objects linked whole), so the
//   model is novtable, as in the landed CCmdQueue::~CCmdQueue row.
// Leaf: ?GetDueCommand@CCmdQueue@@UAEJPAPAVCDeferredCommand@@J@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);   // IAT 0x0143FEAC
#define WAIT_OBJECT_0 0
#define E_ABORT ((long)0x80004004L)

long CCmdQueue::GetDueCommand(CDeferredCommand** ppCmd, long msTimeout)
{
    // loop until we timeout or find a due command
    for (;;) {

        {
            CAutoLock lock(&m_Lock);


            // find the earliest command

            // check the presentation time and the
            // stream time list to find the earliest

            CDeferredCommand* pCmd = 0;

            if (m_listPresentation.GetCount() > 0) {
                POSITION pos = m_listPresentation.GetHeadPosition();
                pCmd = m_listPresentation.Get(pos);
            }

            if (m_bRunning && (m_listStream.GetCount() > 0)) {
                POSITION pos = m_listStream.GetHeadPosition();
                CDeferredCommand* pStrm = m_listStream.Get(pos);

                CRefTime t = pStrm->GetTime() + m_StreamTimeOffset;
                if (!pCmd || (t < pCmd->GetTime())) {
                    pCmd = pStrm;
                }
            }

            //  if we have found one, is it due?
            if (pCmd) {
                if (CheckTime(pCmd->GetTime(), pCmd->IsStreamTime())) {

                    // yes it's due - addref it
                    pCmd->AddRef();
                    *ppCmd = pCmd;
                    return S_OK;
                }
            }
        }

        // block until the advise is signalled
        if (WaitForSingleObject(m_evDue, msTimeout) != WAIT_OBJECT_0) {
            return E_ABORT;
        }
    }
}
