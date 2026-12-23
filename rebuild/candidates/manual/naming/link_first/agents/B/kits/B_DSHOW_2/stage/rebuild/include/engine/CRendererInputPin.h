#ifndef FABLE_ENGINE_CRENDERERINPUTPIN_H
#define FABLE_ENGINE_CRENDERERINPUTPIN_H
// DirectShow BaseClasses (dxsdk-sum2004): CBaseInputPin (amfilter.h, 0xD8 bytes) and CRendererInputPin (renbase.h, 0xE0 bytes).
// Class tables of CRendererInputPin: 0x012BF408 (CUnknown part, 15 slots), 0x012BF3C0 (IPin, 18), 0x012BF3AC (IQualityControl, 5) and
// 0x012BF388 (IMemInputPin, 9). CBaseInputPin is AM_NOVTABLE and has none of its own in retail. Every slot name: the vendor object
// BaseClasses/renbase.obj; the addresses are the retail slots.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#include "rebuild_abi.h"
#include "engine/CBasePin.h"
struct IMemAllocator;
struct _AllocatorProperties;
struct FABLE_AM_NOVTABLE IMemInputPin : public IUnknown {                                      // strmif.h
    virtual long __stdcall GetAllocator(IMemAllocator** ppAllocator) = 0;                                  // 3
    virtual long __stdcall NotifyAllocator(IMemAllocator* pAllocator, int bReadOnly) = 0;                  // 4
    virtual long __stdcall GetAllocatorRequirements(_AllocatorProperties* pProps) = 0;                     // 5
    virtual long __stdcall Receive(IMediaSample* pSample) = 0;                                             // 6
    virtual long __stdcall ReceiveMultiple(IMediaSample** pSamples, long nSamples, long* nSamplesProcessed) = 0;   // 7
    virtual long __stdcall ReceiveCanBlock() = 0;                                                          // 8
};
struct tagAM_SAMPLE2_PROPERTIES {                                            // strmif.h, 0x30 bytes
    unsigned long cbData;
    unsigned long dwTypeSpecificFlags;
    unsigned long dwSampleFlags;
    long          lActual;
    REFERENCE_TIME tStart;
    REFERENCE_TIME tStop;
    unsigned long dwStreamId;
    _AMMediaType* pMediaType;
    unsigned char* pbBuffer;
    long          cbBuffer;
};
typedef tagAM_SAMPLE2_PROPERTIES AM_SAMPLE2_PROPERTIES;
class FABLE_AM_NOVTABLE CBaseInputPin : public CBasePin, public IMemInputPin {   // IMemInputPin +0x98
protected:
    IMemAllocator* m_pAllocator;                   // +0x9C
    unsigned char  m_bReadOnly;                    // +0xA0
    unsigned char  m_bFlushing;                    // +0xA1
    AM_SAMPLE2_PROPERTIES m_SampleProps;           // +0xA8
public:
    CBaseInputPin(unsigned short* pObjectName, CBaseFilter* pFilter, CCritSec* pLock, long* phr, const unsigned short* pName);   // 0x00CAC260
    virtual ~CBaseInputPin();                      // 0x00CA8940
    // DECLARE_IUNKNOWN, inline in amfilter.h: 0x00CA53C0, 0x00CA53F0 and 0x00CA5510 stand in the CRendererInputPin unit
    long __stdcall QueryInterface(const GUID& riid, void** ppv) { return GetOwner()->QueryInterface(riid, ppv); }
    unsigned long __stdcall AddRef() { return GetOwner()->AddRef(); }
    unsigned long __stdcall Release() { return GetOwner()->Release(); }
    long __stdcall NonDelegatingQueryInterface(const GUID& riid, void** ppv);                              // 0x00CA89A0
    long __stdcall GetAllocator(IMemAllocator** ppAllocator);                                              // 0x00CA89F0
    long __stdcall NotifyAllocator(IMemAllocator* pAllocator, int bReadOnly);                              // 0x00CA8AC0
    long __stdcall GetAllocatorRequirements(_AllocatorProperties* pProps);                                 // 0x00CA8EC0
    long __stdcall Receive(IMediaSample* pSample);
    long __stdcall ReceiveMultiple(IMediaSample** pSamples, long nSamples, long* nSamplesProcessed);       // 0x00CA8CF0
    long __stdcall ReceiveCanBlock();                                                                      // 0x00CA8D50
    long __stdcall BeginFlush();
    long __stdcall EndFlush();
    long __stdcall Notify(IBaseFilter* pSender, Quality q);                                                // 0x00CA8E70
    long BreakConnect();                                                                                   // 0x00CA8B50
    long Inactive();
    virtual long CheckStreaming();                 // slot 14 of the CUnknown table, 0x00CA8ED0
};
class CRendererInputPin : public CBaseInputPin {
protected:
    CBaseRenderer* m_pRenderer;                    // +0xD8
public:
    CRendererInputPin(CBaseRenderer* pRenderer, long* phr, const unsigned short* pPinName);                // 0x00CA4F40
    // no destructor in renbase.h: the compiler's own is 0x00CA7200
    long BreakConnect();                                                                                   // 0x00CA5170
    long CompleteConnect(IPin* pReceivePin);                                                               // 0x00CA5190
    long SetMediaType(const CMediaType* pmt);                                                              // 0x00CA5230
    long CheckMediaType(const CMediaType* pmt);                                                            // 0x00CA5200
    long Active();                                                                                         // 0x00CA5210
    long Inactive();                                                                                       // 0x00CA5220
    long __stdcall QueryId(unsigned short** Id);                                                           // 0x00CA51C0
    long __stdcall EndOfStream();                                                                          // 0x00CA4F90
    long __stdcall BeginFlush();                                                                           // 0x00CA5030
    long __stdcall EndFlush();                                                                             // 0x00CA50D0
    long __stdcall Receive(IMediaSample* pMediaSample);                                                    // 0x00CA7210
};
FABLE_STATIC_ASSERT(sizeof(CBaseInputPin) == 0xd8);
FABLE_STATIC_ASSERT(sizeof(CRendererInputPin) == 0xe0);
#endif // FABLE_ENGINE_CRENDERERINPUTPIN_H
