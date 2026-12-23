// CCmdQueue::~CCmdQueue() -- releases queued DirectShow commands, clears both lists, and tears down the clock/event/critical section
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ??1CCmdQueue@@UAE@XZ -- 251 bytes verified against Fable.exe 0x00CAF580
// Retail: 00CAF580, 251 bytes. Correct owner is Microsoft's DirectShow CCmdQueue, not the propagated CEngineLandscapePatch label.
// Provenance: Microsoft DirectShow base classes ctlutil.cpp SHA256 8bb02b6f6940abbb29581992f5fe9c5fe7613eb5973fd6a39c2e8ff3da548b29, lines 2143-2171;
// ctlutil.h SHA256 2f0188b624aeb02f839f54344252ab6a9cff521490335fdb1f63d3e5c15d125c, CCmdQueue declaration lines 768-902;
// wxlist.h SHA256 5d6305a25f44a238b6d358ba2c0c40f469fec08b250c087be2b4ae837f33e634, CBaseList/CGenericList; wxutil.h SHA256 06bcb8348fe9cb5f1f29e59f4a2b7208f42ee569273fa9e5e8f4b9785489b4fa.
// Native projection: adjacent CAF500 ctor proves the critical section begins +8, list objects +20/+38 and event +50; this is an 8-byte retail prefix view.
// Keep its first 8 bytes opaque: no identity is assigned to +4. Clock is +60, running +64, and the two REFERENCE_TIME values occupy +58 and +68.
// CB1380 is the CBaseList GetNextI(position&) helper; CB1340 is RemoveAll; CB1890 is CBaseList::~CBaseList (RemoveAll plus node-cache cleanup);
// CB01B0 is CAMEvent::~CAMEvent; 143FDE4 is DeleteCriticalSection. The body follows the public CCmdQueue destructor order and retains native COM slots.
// Leaf: ??1CCmdQueue@@UAE@XZ
// Flags: /EHsc
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CCmdQueue.h"

CCmdQueue::~CCmdQueue()
{
    POSITION pos = m_listPresentation.GetHeadPosition();
    while (pos) {
        CDeferredCommand* pCmd = m_listPresentation.GetNext(pos);
        pCmd->Release();
    }
    m_listPresentation.RemoveAll();

    pos = m_listStream.GetHeadPosition();
    while (pos) {
        CDeferredCommand* pCmd = m_listStream.GetNext(pos);
        pCmd->Release();
    }
    m_listStream.RemoveAll();

    if (m_pClock) {
        if (m_dwAdvise) {
            m_pClock->Unadvise(m_dwAdvise);
            m_dwAdvise = 0;
        }
        m_pClock->Release();
    }
}
