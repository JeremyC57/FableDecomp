#ifndef FABLE_ENGINE_CDYNAMICOUTPUTPIN_PASS23_H
#define FABLE_ENGINE_CDYNAMICOUTPUTPIN_PASS23_H
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBaseOutputPin.h"
struct FABLE_AM_NOVTABLE IPinFlowControl : IUnknown {
    virtual long __stdcall Block(unsigned long,void*) = 0;
};
struct IGraphConfig;
class CDynamicOutputPin : public CBaseOutputPin, public IPinFlowControl {
public:
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
    // Retail opt-in (B_DSHOW_2, rows 0x00CAC300 and 0x00CAB770): amfilter.h's TCHAR and CHAR overloads, and Initialize 0x00CA9720, which both expand.
    CDynamicOutputPin(unsigned short*,CBaseFilter*,CCritSec*,long*,const unsigned short*);
    CDynamicOutputPin(char*,CBaseFilter*,CCritSec*,long*,const unsigned short*);
    long Initialize();
#else
    CDynamicOutputPin(const unsigned short*,CBaseFilter*,CCritSec*,long*,const unsigned short*);
#endif
    ~CDynamicOutputPin();
    long __stdcall QueryInterface(const GUID&,void**);
    unsigned long __stdcall AddRef();
    unsigned long __stdcall Release();
    long __stdcall NonDelegatingQueryInterface(const GUID&,void**);
    long __stdcall Disconnect();
    long __stdcall Block(unsigned long,void*);
    void SetConfigInfo(IGraphConfig*,void*);
    long DeliverBeginFlush();
    long DeliverEndFlush();
    long Inactive();
    long Active();
    long CompleteConnect(IPin*);
    virtual long StartUsingOutputPin();
    virtual void StopUsingOutputPin();
    virtual bool StreamingThreadUsingOutputPin();
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_CHANGEOUTPUTFORMAT
    // Retail opt-in (CX1_MTYPE_1, row 0x00CAC4A0): amfilter.h's format-change members (strmbase vendor-proof
    // ?ChangeOutputFormat@CDynamicOutputPin@@QAEJPBU_AMMediaType@@_J1N@Z 0x00CAC4A0, ?ChangeMediaType@CDynamicOutputPin@@QAEJPBVCMediaType@@@Z 0x00CAB990).
    long ChangeOutputFormat(const _AMMediaType*,REFERENCE_TIME,REFERENCE_TIME,double);
    long ChangeMediaType(const CMediaType*);
#endif
protected:
    enum BLOCK_STATE { NOT_BLOCKED,PENDING,BLOCKED };
    CCritSec m_BlockStateLock;
    void* m_hUnblockOutputPinEvent;
    void* m_hNotifyCallerPinBlockedEvent;
    BLOCK_STATE m_BlockState;
    unsigned long m_dwBlockCallerThreadID;
    unsigned long m_dwNumOutstandingOutputPinUsers;
    void* m_hStopEvent;
    IGraphConfig* m_pGraphConfig;
    int m_bPinUsesReadOnlyAllocator;
};
// Layout: SDK amfilter.h and CAB770; flow interface+a0, lock+a4, events+bc/c0,
// state+c4, thread+c8, users+cc, stop+d0, graph+d4, allocator flag+d8.
FABLE_STATIC_ASSERT_AT(42,sizeof(CDynamicOutputPin)==0xe0);
#endif
#endif
