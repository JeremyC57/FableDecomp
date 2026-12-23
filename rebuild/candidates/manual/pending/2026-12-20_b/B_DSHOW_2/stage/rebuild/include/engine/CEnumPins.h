#ifndef FABLE_ENGINE_CENUMPINS_H
#define FABLE_ENGINE_CENUMPINS_H
// DirectShow BaseClasses amfilter.h (dxsdk-sum2004): CEnumPins, class table 0x012BF69C (8 slots; every slot name: BaseClasses/amfilter.obj), 0x30 bytes.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#include "rebuild_abi.h"
#include "engine/CBasePin.h"
#include "engine/CBaseList.h"
struct FABLE_AM_NOVTABLE IEnumPins : IUnknown {                 // strmif.h
    virtual long __stdcall Next(unsigned long, IPin**, unsigned long*) = 0;  // 3
    virtual long __stdcall Skip(unsigned long) = 0;                          // 4
    virtual long __stdcall Reset() = 0;                                      // 5
    virtual long __stdcall Clone(IEnumPins**) = 0;                           // 6
};
class CEnumPins : public IEnumPins {            // amfilter.h, 0x30 bytes (the model of the landed 0x00CABED0)
    int                    m_Position;          // +0x04
    int                    m_PinCount;          // +0x08
    CBaseFilter*           m_pFilter;           // +0x0C
    long                   m_Version;           // +0x10
    long                   m_cRef;              // +0x14
    CGenericList<CBasePin> m_PinCache;          // +0x18
public:
    CEnumPins(CBaseFilter*, CEnumPins*);                                    // 0x00CABE00
    virtual ~CEnumPins();
    long __stdcall QueryInterface(const GUID&, void**);                     // 0x00CA7A80
    unsigned long __stdcall AddRef();                                       // 0x00CA7AE0
    unsigned long __stdcall Release();                                      // 0x00CA7B00
    long __stdcall Next(unsigned long, IPin**, unsigned long*);             // 0x00CAAFC0
    long __stdcall Skip(unsigned long);                                     // 0x00CAB0E0
    long __stdcall Reset();                                                 // 0x00CA7B30
    long __stdcall Clone(IEnumPins**);                                      // 0x00CABED0
};
FABLE_STATIC_ASSERT(sizeof(CEnumPins) == 0x30);
#endif // FABLE_ENGINE_CENUMPINS_H
