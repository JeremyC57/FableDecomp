#ifndef FABLE_ENGINE_CMEMALLOCATOR_H
#define FABLE_ENGINE_CMEMALLOCATOR_H
// DirectShow BaseClasses amfilter.h (dxsdk-sum2004): CBaseAllocator (CUnknown +0x00, IMemAllocatorCallbackTemp +0x0C, CCritSec +0x10, the free
// list and the counters +0x28..+0x5F) and CMemAllocator (the buffer at +0x60). Class tables of CMemAllocator: 0x012BF83C (CUnknown part, 6 slots)
// and 0x012BF810 (IMemAllocatorCallbackTemp part, 11 slots); CBaseAllocator is AM_NOVTABLE and has none of its own in retail.
// Every slot name: the vendor object BaseClasses/amfilter.obj; the addresses are the retail slots.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#ifdef FABLE_RETAIL_CMEMALLOCATOR_CTORS            // for the constructors of the two classes and CreateInstance: CCritSec's and CSampleList's constructors
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreW(void* attributes, long initial, long maximum, const unsigned short* name);   // IAT 0x0143FE54
#endif
#include "rebuild_abi.h"
#include "engine/CBaseOutputPin.h"                 // CUnknown, CCritSec, IMediaSample, _AllocatorProperties
class CMediaSample;
struct IMemAllocatorNotifyCallbackTemp;
struct FABLE_AM_NOVTABLE IMemAllocator : IUnknown {                  // strmif.h
    virtual long __stdcall SetProperties(_AllocatorProperties* pRequest, _AllocatorProperties* pActual) = 0;          // 3
    virtual long __stdcall GetProperties(_AllocatorProperties* pProps) = 0;                                          // 4
    virtual long __stdcall Commit() = 0;                                                                             // 5
    virtual long __stdcall Decommit() = 0;                                                                           // 6
    virtual long __stdcall GetBuffer(IMediaSample** ppBuffer, REFERENCE_TIME* pStartTime, REFERENCE_TIME* pEndTime,
                                     unsigned long dwFlags) = 0;                                                     // 7
    virtual long __stdcall ReleaseBuffer(IMediaSample* pBuffer) = 0;                                                 // 8
};
struct FABLE_AM_NOVTABLE IMemAllocatorCallbackTemp : IMemAllocator { // strmif.h
    virtual long __stdcall SetNotify(IMemAllocatorNotifyCallbackTemp* pNotify) = 0;                                  // 9
    virtual long __stdcall GetFreeCount(long* plBuffersFree) = 0;                                                    // 10
};
class FABLE_AM_NOVTABLE CBaseAllocator : public CUnknown, public IMemAllocatorCallbackTemp, public CCritSec {
protected:
#ifdef FABLE_RETAIL_CMEMALLOCATOR_ALLOC            // for CMemAllocator::Alloc, which expands CSampleList::Add; include engine/CMediaSample.h first
    static CMediaSample*& NextSample(CMediaSample* sample) { return sample->m_pNext; }
#endif
    class CSampleList {
    public:
#ifdef FABLE_RETAIL_CMEMALLOCATOR_ALLOC
        void Add(CMediaSample* sample) { CBaseAllocator::NextSample(sample) = m_List; m_List = sample; m_nOnList++; }
#endif
#ifdef FABLE_RETAIL_CMEMALLOCATOR_CTORS
        CSampleList() : m_List(0), m_nOnList(0) { }
#endif
        CMediaSample* m_List;
        int           m_nOnList;
    };
    CSampleList m_lFree;                           // +0x28
    void* m_hSem;                                  // +0x30
    long  m_lWaiting;                              // +0x34
    long  m_lCount;                                // +0x38
    long  m_lAllocated;                            // +0x3C
    long  m_lSize;                                 // +0x40
    long  m_lAlignment;                            // +0x44
    long  m_lPrefix;                               // +0x48
    int   m_bChanged;                              // +0x4C
    int   m_bCommitted;                            // +0x50
    int   m_bDecommitInProgress;                   // +0x54
    IMemAllocatorNotifyCallbackTemp* m_pNotify;    // +0x58
    int   m_fEnableReleaseCallback;                // +0x5C
    virtual void Free() = 0;                       // primary slot 4
    virtual long Alloc();                          // primary slot 5
public:
    CBaseAllocator(unsigned short*, IUnknown*, long*, int bEvent = 1, int fEnableReleaseCallback = 0);
    virtual ~CBaseAllocator();                     // 0x00CA9D00
    long __stdcall QueryInterface(const GUID& riid, void** ppv);                                                     // 0x00CAA470
    unsigned long __stdcall AddRef();                                                                                // 0x00CAA480
    unsigned long __stdcall Release();                                                                               // 0x00CAA490
    long __stdcall NonDelegatingQueryInterface(const GUID& riid, void** ppv);                                        // 0x00CA9D70
    long __stdcall SetProperties(_AllocatorProperties* pRequest, _AllocatorProperties* pActual);
    long __stdcall GetProperties(_AllocatorProperties* pProps);                                                      // 0x00CA9EC0
    long __stdcall Commit();                                                                                         // 0x00CAA0A0
    long __stdcall Decommit();                                                                                       // 0x00CAA160
    long __stdcall GetBuffer(IMediaSample** ppBuffer, REFERENCE_TIME* pStartTime, REFERENCE_TIME* pEndTime, unsigned long dwFlags);   // 0x00CA9F20
    long __stdcall ReleaseBuffer(IMediaSample* pBuffer);                                                             // 0x00CABB70
    long __stdcall SetNotify(IMemAllocatorNotifyCallbackTemp* pNotify);                                              // 0x00CA9FC0
    long __stdcall GetFreeCount(long* plBuffersFree);                                                                // 0x00CAA040
};
class CMemAllocator : public CBaseAllocator {
protected:
    unsigned char* m_pBuffer;                      // +0x60
    void Free();                                   // 0x00CAA3B0
    void ReallyFree();                             // 0x00CAA3C0
    long Alloc();                                  // 0x00CAC640
public:
    CMemAllocator(unsigned short*, IUnknown*, long*);
#ifdef FABLE_RETAIL_CMEMALLOCATOR_CTORS
    static CUnknown* __stdcall CreateInstance(IUnknown* pUnk, long* phr);                                            // 0x00CAC9D0
#endif
    ~CMemAllocator();                              // 0x00CAA410
    long __stdcall SetProperties(_AllocatorProperties* pRequest, _AllocatorProperties* pActual);                     // 0x00CAA290
};
FABLE_STATIC_ASSERT(sizeof(CBaseAllocator) == 0x60);
FABLE_STATIC_ASSERT(sizeof(CMemAllocator) == 0x64);
#endif // FABLE_ENGINE_CMEMALLOCATOR_H
