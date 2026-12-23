#ifndef FABLE_ENGINE_CCMDQUEUE_H
#define FABLE_ENGINE_CCMDQUEUE_H
// DirectShow BaseClasses ctlutil.h (strmbase, DX9 SDK Summer 2004): the queue of deferred commands of a filter graph object. The names and the order of
// the members are those of ctlutil.h; only what the rows need is declared. Spellings: rebuild/oracles/vendor_signatures.tsv (ctlutil.cpp).
// Layout: CDeferredCommand 0x50 bytes, IDeferredCommand at +0x0C; CCmdQueue 0x70 bytes, CCritSec at +0x08, the two lists at +0x20 and +0x38.
// First users (B_DSHOW_3): the CCmdQueue rows 0x00CAF680 to 0x00CB0040.
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_CREFTIME_ADD
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseVideoRenderer.h"
#include "engine/CBaseList.h"

struct tagVARIANT;
struct tagDISPPARAMS { tagVARIANT* rgvarg; long* rgdispidNamedArgs; unsigned int cArgs; unsigned int cNamedArgs; };

struct IDeferredCommand : IUnknown {                                                            // control.h
    virtual long __stdcall Cancel() = 0;                                                        // 3
    virtual long __stdcall Confidence(long* pConfidence) = 0;                                   // 4
    virtual long __stdcall Postpone(double newtime) = 0;                                        // 5
    virtual long __stdcall GetHResult(long* phrResult) = 0;                                     // 6
};

class CDispParams : public tagDISPPARAMS {
public:
    CDispParams(unsigned int nArgs, tagVARIANT* pArgs, long* phr = 0);
    ~CDispParams();
};

class CBaseDispatch {
    struct ITypeInfo* m_pti;                                                                    // +0x00
public:
    ~CBaseDispatch();
};

class CCmdQueue;

class CDeferredCommand : public CUnknown, public IDeferredCommand {
public:
    CDeferredCommand(CCmdQueue* pQ, IUnknown* pUnk, long* phr, IUnknown* pUnkExecutor, double time, _GUID* iid, long dispidMethod, short wFlags,
                     long cArgs, tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream);   // 0x00CAF230
    long __stdcall QueryInterface(const _GUID& riid, void** ppv);
    unsigned long __stdcall AddRef();
    unsigned long __stdcall Release();
    long __stdcall NonDelegatingQueryInterface(const _GUID& riid, void** ppv);
    long __stdcall Cancel();
    long __stdcall Confidence(long* pConfidence);
    long __stdcall Postpone(double newtime);
    long __stdcall GetHResult(long* phrResult);
    int IsStreamTime() { return m_bStream; }
    CRefTime GetTime() { return m_time; }
protected:
    CCmdQueue* m_pQueue;                                                                        // +0x10
    IUnknown* m_pUnk;                                                                           // +0x14
    REFERENCE_TIME m_time;                                                                      // +0x18
    _GUID* m_iid;                                                                               // +0x20
    long m_dispidMethod;                                                                        // +0x24
    short m_wFlags;                                                                             // +0x28
    tagVARIANT* m_pvarResult;                                                                   // +0x2c
    int m_bStream;                                                                              // +0x30
    CDispParams m_DispParams;                                                                   // +0x34
    long m_DispId;                                                                              // +0x44
    CBaseDispatch m_Dispatch;                                                                   // +0x48
    long m_hrResult;                                                                            // +0x4c
};
FABLE_STATIC_ASSERT(sizeof(CDeferredCommand) == 0x50);

class FABLE_AM_NOVTABLE CCmdQueue {
public:
    CCmdQueue();                                                                                // 0x00CAF500
    virtual ~CCmdQueue();                                                                       // 0x00CAF580
    virtual long New(CDeferredCommand** ppCmd, IUnknown* pUnk, double time, _GUID* iid, long dispidMethod, short wFlags, long cArgs,
                     tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream);   // 0x00CAF680
    virtual long Insert(CDeferredCommand* pCmd);                                                // 0x00CAFE90
    virtual long Remove(CDeferredCommand* pCmd);                                                // 0x00CAFF70
    virtual long SetSyncSource(IReferenceClock* pClock);                                        // 0x00CB0040
    virtual long Run(REFERENCE_TIME tStreamTimeOffset);                                         // 0x00CAF820
    virtual long EndRun();                                                                      // 0x00CAF890
    virtual long GetDueCommand(CDeferredCommand** ppCmd, long msTimeout);                       // 0x00CAF8F0
    virtual long GetCommandDueFor(REFERENCE_TIME tStream, CDeferredCommand** ppCmd);            // 0x00CAFA10
#ifdef FABLE_RETAIL_CCMDQUEUE_CHECKTIME
    // In the class in ctlutil.h. The body is written from the retail bytes of 0x00CAE170: 0 without a clock or for a stream time while not running;
    // a stream time gets the offset +0x68; then the clock's time (slot 3) is compared. 0x00CAFA10 has it expanded, 0x00CAF8F0 calls the copy.
    int CheckTime(CRefTime time, int bStream)
    {
        if (m_pClock == 0 || (bStream && !m_bRunning))
            return 0;
        if (bStream)
            time += m_StreamTimeOffset;
        CRefTime now;
        m_pClock->GetTime(&now.m_time);
        return time <= now;
    }
#else
    int CheckTime(CRefTime time, int bStream);                                                  // 0x00CAE170
#endif
protected:
    CCritSec m_Lock;                                                                            // +0x08
    CGenericList<CDeferredCommand> m_listPresentation;                                          // +0x20
    CGenericList<CDeferredCommand> m_listStream;                                                // +0x38
    CAMEvent m_evDue;                                                                           // +0x50
    void SetTimeAdvise();                                                                       // 0x00CAF750
    unsigned long m_dwAdvise;                                                                   // +0x54
    CRefTime m_tCurrentAdvise;                                                                  // +0x58
    IReferenceClock* m_pClock;                                                                  // +0x60
    int m_bRunning;                                                                             // +0x64
    CRefTime m_StreamTimeOffset;                                                                // +0x68
};
FABLE_STATIC_ASSERT(sizeof(CCmdQueue) == 0x70);
#endif
