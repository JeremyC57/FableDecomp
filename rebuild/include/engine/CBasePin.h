#ifndef FABLE_ENGINE_CBASEPIN_PASS23_H
#define FABLE_ENGINE_CBASEPIN_PASS23_H
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_CBASEVIDEORENDERER_PORTABLE_SDK_PASS23
#define FABLE_RETAIL_CUNKNOWN_SDK_REFCOUNT_PASS23
#include "engine/CBaseVideoRenderer.h"
#include "engine/CMediaType.h"
enum _PinDirection { PINDIR_INPUT,PINDIR_OUTPUT };
typedef _PinDirection PIN_DIRECTION;
struct _PinInfo { IBaseFilter* pFilter; PIN_DIRECTION dir; unsigned short achName[128]; };
struct IEnumMediaTypes;
struct FABLE_AM_NOVTABLE IPin : IUnknown {   // strmif.h: MIDL_INTERFACE, a class without a table of its own
    virtual long __stdcall Connect(IPin*,const _AMMediaType*) = 0;           // 3  (pReceivePin, pmt)
    virtual long __stdcall ReceiveConnection(IPin*,const _AMMediaType*) = 0;   // 4  (pConnector, pmt)
    virtual long __stdcall Disconnect() = 0;                                 // 5
    virtual long __stdcall ConnectedTo(IPin**) = 0;                          // 6  (pPin)
    virtual long __stdcall ConnectionMediaType(_AMMediaType*) = 0;           // 7  (pmt)
    virtual long __stdcall QueryPinInfo(_PinInfo*) = 0;                      // 8  (pInfo)
    virtual long __stdcall QueryDirection(PIN_DIRECTION*) = 0;               // 9  (pPinDir)
    virtual long __stdcall QueryId(unsigned short**) = 0;                    // 10 (Id)
    virtual long __stdcall QueryAccept(const _AMMediaType*) = 0;             // 11 (pmt)
    virtual long __stdcall EnumMediaTypes(IEnumMediaTypes**) = 0;            // 12 (ppEnum)
    virtual long __stdcall QueryInternalConnections(IPin**,unsigned long*) = 0;   // 13 (apPin, nPin)
    virtual long __stdcall EndOfStream() = 0;                                // 14
    virtual long __stdcall BeginFlush() = 0;                                 // 15
    virtual long __stdcall EndFlush() = 0;                                   // 16
    virtual long __stdcall NewSegment(REFERENCE_TIME,REFERENCE_TIME,double) = 0;   // 17 (tStart, tStop, dRate)
};
// Layout: SDK amfilter.h; native CA97A0 IPin+0c, connected+18, lock+20,
// BreakConnect primary slot11. Native CAB770 confirms the downstream layout.
// Not declared here, amfilter.h: protected long AttemptConnection(IPin* pReceivePin, const CMediaType* pmt) 0x00CA7DC0, TryMediaTypes(IPin* pReceivePin,
// const CMediaType* pmt, IEnumMediaTypes* pEnum) 0x00CA7E90 and AgreeMediaType(IPin* pReceivePin, const CMediaType* pmt) 0x00CA7FB0; the empty inline
// DisplayPinInfo and DisplayTypeInfo; public inline Name() (m_pName), IsConnected() and GetConnected() (m_Connected) and IsStopped() (m_pFilter's m_State is
// State_Stopped). The three IUnknown members forward to GetOwner(), and QueryInternalConnections returns 0x80004001 (E_NOTIMPL).
// IEnumMediaTypes, strmif.h: Next 3, Skip 4, Reset 5, Clone 6. mtype.h: ~CMediaType 0x00CB1CC0, CMediaType() 0x00CB1D00, IsPartiallySpecified 0x00CB1AE0,
// MatchesPartial 0x00CB1B20, DeleteMediaType 0x00CB1F20, CreateMediaType 0x00CB1F70.
class FABLE_AM_NOVTABLE CBasePin : public CUnknown, public IPin, public IQualityControl {   // IPin +0x0C, IQualityControl +0x10
protected:
    unsigned short* m_pName;                                                 // +0x14
    IPin* m_Connected;                                                       // +0x18
    PIN_DIRECTION m_dir;                                                     // +0x1C
    CCritSec* m_pLock;                                                       // +0x20
    bool m_bRunTimeError;                                                    // +0x24
    bool m_bCanReconnectWhenActive;                                          // +0x25
    bool m_bTryMyTypesFirst;                                                 // +0x26
    CBaseFilter* m_pFilter;                                                  // +0x28
    IQualityControl* m_pQSink;                                               // +0x2C
    long m_TypeVersion;                                                      // +0x30
    CMediaType m_mt;                                                         // +0x34
    CRefTime m_tStart;                                                       // +0x80
    CRefTime m_tStop;                                                        // +0x88
    double m_dRate;                                                          // +0x90
    long __stdcall DisconnectInternal();
public:
#ifdef FABLE_RETAIL_STRMBASE_TABLES
    CBasePin(unsigned short*,CBaseFilter*,CCritSec*,long*,const unsigned short*,PIN_DIRECTION);   // amfilter.h (TCHAR*), 0x00CAC070
#else
    CBasePin(const unsigned short*,CBaseFilter*,CCritSec*,long*,const unsigned short*,PIN_DIRECTION);
#endif
#ifdef FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
    // Retail opt-in (B_DSHOW_2, rows 0x00CAB770 and 0x00CAC300): amfilter.h's CHAR overload, 0x00CAB370, and the inline SetReconnectWhenActive.
    CBasePin(char*,CBaseFilter*,CCritSec*,long*,const unsigned short*,PIN_DIRECTION);
    void SetReconnectWhenActive(bool bCanReconnect) { m_bCanReconnectWhenActive = bCanReconnect; }
    int IsConnected() { return m_Connected != 0; }                           // amfilter.h inline (B_DSHOW_3)
#endif
    virtual ~CBasePin();
    long __stdcall QueryInterface(const GUID&,void**);
    unsigned long __stdcall AddRef();
    unsigned long __stdcall Release();
    long __stdcall NonDelegatingQueryInterface(const GUID&,void**);
    unsigned long __stdcall NonDelegatingRelease();
    unsigned long __stdcall NonDelegatingAddRef();
    long __stdcall Connect(IPin*,const _AMMediaType*);
    long __stdcall ReceiveConnection(IPin*,const _AMMediaType*);
    long __stdcall Disconnect();
    long __stdcall ConnectedTo(IPin**);
    long __stdcall ConnectionMediaType(_AMMediaType*);
    long __stdcall QueryPinInfo(_PinInfo*);
    long __stdcall QueryDirection(PIN_DIRECTION*);
    long __stdcall QueryId(unsigned short**);
    long __stdcall QueryAccept(const _AMMediaType*);
    long __stdcall EnumMediaTypes(IEnumMediaTypes**);
    long __stdcall QueryInternalConnections(IPin**,unsigned long*);
    long __stdcall EndOfStream();
    long __stdcall NewSegment(REFERENCE_TIME,REFERENCE_TIME,double);
    long __stdcall Notify(IBaseFilter*,Quality);
    long __stdcall SetSink(IQualityControl*);
    virtual long GetMediaTypeVersion();                                      // primary slot 4
    virtual long Active();                                                   // 5
    virtual long Inactive();                                                 // 6
    virtual long Run(REFERENCE_TIME);                                        // 7  (tStart)
    virtual long CheckMediaType(const CMediaType*) = 0;                      // 8
    virtual long SetMediaType(const CMediaType*);                            // 9
    virtual long CheckConnect(IPin*);                                        // 10
    virtual long BreakConnect();                                             // 11
    virtual long CompleteConnect(IPin*);                                     // 12 (pReceivePin)
    virtual long GetMediaType(int,CMediaType*);                              // 13 (iPosition, pMediaType)
};
FABLE_STATIC_ASSERT_AT(84,sizeof(CBasePin)==0x98);
#endif
#endif
