#ifndef FABLE_ENGINE_CBASEOUTPUTPIN_PASS23_H
#define FABLE_ENGINE_CBASEOUTPUTPIN_PASS23_H
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
struct IMemAllocator;
struct IMemInputPin;
struct _AllocatorProperties { long cBuffers,cbBuffer,cbAlign,cbPrefix; };
class FABLE_AM_NOVTABLE CBaseOutputPin : public CBasePin {
protected:
    IMemAllocator* m_pAllocator;                                             // +0x98
    IMemInputPin* m_pInputPin;                                               // +0x9C
public:
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
    // Retail opt-in (B_DSHOW_2, rows 0x00CAB770 and 0x00CAC300): both overloads with their amfilter.cpp bodies, which the constructors of CDynamicOutputPin expand.
    CBaseOutputPin(unsigned short* pObjectName,CBaseFilter* pFilter,CCritSec* pLock,long* phr,const unsigned short* pName)
        : CBasePin(pObjectName,pFilter,pLock,phr,pName,PINDIR_OUTPUT), m_pAllocator(0), m_pInputPin(0) {}
    CBaseOutputPin(char* pObjectName,CBaseFilter* pFilter,CCritSec* pLock,long* phr,const unsigned short* pName)
        : CBasePin(pObjectName,pFilter,pLock,phr,pName,PINDIR_OUTPUT), m_pAllocator(0), m_pInputPin(0) {}
#else
    CBaseOutputPin(const unsigned short*,CBaseFilter*,CCritSec*,long*,const unsigned short*);
#endif
    long CompleteConnect(IPin*);
    virtual long DecideAllocator(IMemInputPin*,IMemAllocator**);             // primary slot 14 (pPin, pAlloc)
    virtual long DecideBufferSize(IMemAllocator*,_AllocatorProperties*) = 0;   // 15 (pAlloc, ppropInputRequest)
    virtual long GetDeliveryBuffer(IMediaSample**,REFERENCE_TIME*,REFERENCE_TIME*,unsigned long);   // 16 (ppSample, pStartTime, pEndTime, dwFlags)
    virtual long Deliver(IMediaSample*);                                     // 17
    virtual long InitAllocator(IMemAllocator**);                             // 18 (ppAlloc)
    long CheckConnect(IPin*);
    long BreakConnect();
    long Active();
    long Inactive();
    long __stdcall EndOfStream();
    virtual long DeliverEndOfStream();                                       // 19
    long __stdcall BeginFlush();
    long __stdcall EndFlush();
    virtual long DeliverBeginFlush();                                        // 20
    virtual long DeliverEndFlush();                                          // 21
    virtual long DeliverNewSegment(REFERENCE_TIME,REFERENCE_TIME,double);    // 22 (tStart, tStop, dRate)
};
// Layout: SDK amfilter.h plus native CAB770 allocator98/input9c stores.
FABLE_STATIC_ASSERT_AT(33,sizeof(CBaseOutputPin)==0xa0);
#endif
#endif
