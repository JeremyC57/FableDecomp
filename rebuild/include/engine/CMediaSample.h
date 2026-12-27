#ifndef FABLE_ENGINE_CMEDIASAMPLE_H
#define FABLE_ENGINE_CMEDIASAMPLE_H
// DirectShow BaseClasses amfilter.h (dxsdk-sum2004): CMediaSample, class table 0x012BF6E0 (22 slots; every slot name: BaseClasses/amfilter.obj), 0x48 bytes.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#include "rebuild_abi.h"
#include "engine/CBasePin.h"
void __stdcall DeleteMediaType(_AMMediaType* pmt);              // mtype.h, 0x00CB1F20
struct FABLE_AM_NOVTABLE IMediaSample2 : IMediaSample {         // strmif.h
    virtual long __stdcall GetProperties(unsigned long, unsigned char*) = 0;          // 19
    virtual long __stdcall SetProperties(unsigned long, const unsigned char*) = 0;    // 20
};
class CBaseAllocator;
class CMediaSample : public IMediaSample2 {     // amfilter.h, 0x48 bytes (the model of the landed 0x00CAC640)
protected:
    friend class CBaseAllocator;
    unsigned long   m_dwFlags;                  // +0x04
    unsigned long   m_dwTypeSpecificFlags;      // +0x08
    unsigned char*  m_pBuffer;                  // +0x0C
    long            m_lActual;                  // +0x10
    long            m_cbBuffer;                 // +0x14
    CBaseAllocator* m_pAllocator;               // +0x18
    CMediaSample*   m_pNext;                    // +0x1C
    REFERENCE_TIME  m_Start;                    // +0x20
    REFERENCE_TIME  m_End;                      // +0x28
    LONGLONG        m_MediaStart;               // +0x30
    long            m_MediaEnd;                 // +0x38
    _AMMediaType*   m_pMediaType;               // +0x3C
    unsigned long   m_dwStreamId;               // +0x40
public:
    long            m_cRef;                     // +0x44
    CMediaSample(unsigned short*, CBaseAllocator*, long*, unsigned char*, long);
    virtual ~CMediaSample();                                                // slot 21: the deleting destructor 0x00CAB6D0
    long __stdcall QueryInterface(const GUID&, void**);                     // 0x00CA9000
    unsigned long __stdcall AddRef();                                       // 0x00CA9060
    unsigned long __stdcall Release();                                      // 0x00CA9080
    long __stdcall GetPointer(unsigned char**);                             // 0x00CA9100
    long __stdcall GetSize();                                               // 0x00CA9120
    long __stdcall GetTime(REFERENCE_TIME*, REFERENCE_TIME*);               // 0x00CA9130
    long __stdcall SetTime(REFERENCE_TIME*, REFERENCE_TIME*);               // 0x00CA91A0
    long __stdcall IsSyncPoint();                                           // 0x00CA9290
    long __stdcall SetSyncPoint(int);                                       // 0x00CA92B0
    long __stdcall IsPreroll();                                             // 0x00CA9330
    long __stdcall SetPreroll(int);                                         // 0x00CA9350
    long __stdcall GetActualDataLength();                                   // 0x00CA9380
    long __stdcall SetActualDataLength(long);                               // 0x00CA9390
    long __stdcall GetMediaType(_AMMediaType**);                            // 0x00CA93B0
    long __stdcall SetMediaType(_AMMediaType*);                             // 0x00CA93F0
    long __stdcall IsDiscontinuity();                                       // 0x00CA92E0
    long __stdcall SetDiscontinuity(int);                                   // 0x00CA9300
    long __stdcall GetMediaTime(LONGLONG*, LONGLONG*);                      // 0x00CA9210
    long __stdcall SetMediaTime(LONGLONG*, LONGLONG*);                      // 0x00CA9250
    long __stdcall GetProperties(unsigned long, unsigned char*);            // 0x00CA9450
    long __stdcall SetProperties(unsigned long, const unsigned char*);      // 0x00CA9510
};
FABLE_STATIC_ASSERT(sizeof(CMediaSample) == 0x48);
#endif // FABLE_ENGINE_CMEDIASAMPLE_H
