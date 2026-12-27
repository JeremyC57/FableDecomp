#ifndef FABLE_ENGINE_CENUMMEDIATYPES_H
#define FABLE_ENGINE_CENUMMEDIATYPES_H
// DirectShow BaseClasses amfilter.h (dxsdk-sum2004): CEnumMediaTypes, class table 0x012BF6BC (8 slots; every slot name: BaseClasses/amfilter.obj), 0x14 bytes.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#include "rebuild_abi.h"
#include "engine/CBasePin.h"
struct FABLE_AM_NOVTABLE IEnumMediaTypes : IUnknown {           // strmif.h
    virtual long __stdcall Next(unsigned long, _AMMediaType**, unsigned long*) = 0;   // 3
    virtual long __stdcall Skip(unsigned long) = 0;                                   // 4
    virtual long __stdcall Reset() = 0;                                               // 5
    virtual long __stdcall Clone(IEnumMediaTypes**) = 0;                              // 6
};
class CEnumMediaTypes : public IEnumMediaTypes { // amfilter.h, 0x14 bytes (the model of the landed 0x00CABF70)
    int       m_Position;                        // +0x04
    CBasePin* m_pPin;                            // +0x08
    long      m_Version;                         // +0x0C
    long      m_cRef;                            // +0x10
public:
    CEnumMediaTypes(CBasePin*, CEnumMediaTypes*);                           // 0x00CABF70
    virtual ~CEnumMediaTypes();                                             // slot 7: the deleting destructor 0x00CAB120
    long __stdcall QueryInterface(const GUID&, void**);                     // 0x00CA7BB0
    unsigned long __stdcall AddRef();                                       // 0x00CA7C10
    unsigned long __stdcall Release();                                      // 0x00CA7C30
    long __stdcall Next(unsigned long, _AMMediaType**, unsigned long*);     // 0x00CAB160
    long __stdcall Skip(unsigned long);                                     // 0x00CAB2B0
    long __stdcall Reset();                                                 // 0x00CA7C60
    long __stdcall Clone(IEnumMediaTypes**);                                // 0x00CABFD0
};
FABLE_STATIC_ASSERT(sizeof(CEnumMediaTypes) == 0x14);
#endif // FABLE_ENGINE_CENUMMEDIATYPES_H
