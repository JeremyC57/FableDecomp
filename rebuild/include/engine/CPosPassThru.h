#ifndef FABLE_ENGINE_CPOSPASSTHRU_H
#define FABLE_ENGINE_CPOSPASSTHRU_H
// DirectShow BaseClasses ctlutil.h (dxsdk-sum2004): CMediaPosition, CPosPassThru (class tables 0x012BF940 / 0x012BF8F8 / 0x012BF8E4, 0x1C bytes) and
// CRendererPosPassThru (0x012BF9F0 / 0x012BF9A8 / 0x012BF994, 0x50 bytes). Every slot name: BaseClasses/ctlutil.obj.
#ifndef FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_STRMBASE_TABLES
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#endif
#ifndef FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS                       // CCritSec's inline constructor
#endif
#include "rebuild_abi.h"
#include "engine/CBasePin.h"
struct ITypeInfo;                                                // oaidl.h
struct tagDISPPARAMS;
struct tagVARIANT;
struct tagEXCEPINFO;
struct FABLE_AM_NOVTABLE IDispatch : IUnknown {
    virtual long __stdcall GetTypeInfoCount(unsigned int*) = 0;                                             // 3
    virtual long __stdcall GetTypeInfo(unsigned int, unsigned long, ITypeInfo**) = 0;                       // 4
    virtual long __stdcall GetIDsOfNames(const GUID&, unsigned short**, unsigned int, unsigned long, long*) = 0;   // 5
    virtual long __stdcall Invoke(long, const GUID&, unsigned long, unsigned short, tagDISPPARAMS*, tagVARIANT*, tagEXCEPINFO*, unsigned int*) = 0;   // 6
};
struct FABLE_AM_NOVTABLE IMediaPosition : IDispatch {            // control.h
    virtual long __stdcall get_Duration(double*) = 0;                // 7
    virtual long __stdcall put_CurrentPosition(double) = 0;          // 8
    virtual long __stdcall get_CurrentPosition(double*) = 0;         // 9
    virtual long __stdcall get_StopTime(double*) = 0;                // 10
    virtual long __stdcall put_StopTime(double) = 0;                 // 11
    virtual long __stdcall get_PrerollTime(double*) = 0;             // 12
    virtual long __stdcall put_PrerollTime(double) = 0;              // 13
    virtual long __stdcall put_Rate(double) = 0;                     // 14
    virtual long __stdcall get_Rate(double*) = 0;                    // 15
    virtual long __stdcall CanSeekForward(long*) = 0;                // 16
    virtual long __stdcall CanSeekBackward(long*) = 0;               // 17
};
struct FABLE_AM_NOVTABLE IMediaSeeking : IUnknown {              // strmif.h
    virtual long __stdcall GetCapabilities(unsigned long*) = 0;      // 3
    virtual long __stdcall CheckCapabilities(unsigned long*) = 0;    // 4
    virtual long __stdcall IsFormatSupported(const GUID*) = 0;       // 5
    virtual long __stdcall QueryPreferredFormat(GUID*) = 0;          // 6
    virtual long __stdcall GetTimeFormat(GUID*) = 0;                 // 7
    virtual long __stdcall IsUsingTimeFormat(const GUID*) = 0;       // 8
    virtual long __stdcall SetTimeFormat(const GUID*) = 0;           // 9
    virtual long __stdcall GetDuration(LONGLONG*) = 0;               // 10
    virtual long __stdcall GetStopPosition(LONGLONG*) = 0;           // 11
    virtual long __stdcall GetCurrentPosition(LONGLONG*) = 0;        // 12
    virtual long __stdcall ConvertTimeFormat(LONGLONG*, const GUID*, LONGLONG, const GUID*) = 0;     // 13
    virtual long __stdcall SetPositions(LONGLONG*, unsigned long, LONGLONG*, unsigned long) = 0;     // 14
    virtual long __stdcall GetPositions(LONGLONG*, LONGLONG*) = 0;   // 15
    virtual long __stdcall GetAvailable(LONGLONG*, LONGLONG*) = 0;   // 16
    virtual long __stdcall SetRate(double) = 0;                      // 17
    virtual long __stdcall GetRate(double*) = 0;                     // 18
    virtual long __stdcall GetPreroll(LONGLONG*) = 0;                // 19
};
class CBaseDispatch {                                            // ctlutil.h, 4 bytes
    ITypeInfo* m_pti;
public:
    CBaseDispatch() : m_pti(0) {}
};
class FABLE_AM_NOVTABLE CMediaPosition : public IMediaPosition, public CUnknown {   // IMediaPosition +0x00, CUnknown +0x04
    CBaseDispatch m_basedisp;                                        // +0x10
public:
    CMediaPosition(const unsigned short*, IUnknown*);
    ~CMediaPosition();                                               // made by the compiler in the SDK; its copy is 0x00CAEFB0
    long __stdcall QueryInterface(const GUID& riid, void** ppv) { return GetOwner()->QueryInterface(riid, ppv); }
    unsigned long __stdcall AddRef() { return GetOwner()->AddRef(); }
    unsigned long __stdcall Release() { return GetOwner()->Release(); }
    long __stdcall NonDelegatingQueryInterface(const GUID&, void**);
    long __stdcall GetTypeInfoCount(unsigned int*);                  // 0x00CAD290
    long __stdcall GetTypeInfo(unsigned int, unsigned long, ITypeInfo**);   // 0x00CAD2B0
    long __stdcall GetIDsOfNames(const GUID&, unsigned short**, unsigned int, unsigned long, long*);   // 0x00CAD2E0
    long __stdcall Invoke(long, const GUID&, unsigned long, unsigned short, tagDISPPARAMS*, tagVARIANT*, tagEXCEPINFO*, unsigned int*);   // 0x00CAD300
};
class CPosPassThru : public IMediaSeeking, public CMediaPosition {   // IMediaSeeking +0x00, CMediaPosition +0x04
    IPin* m_pPin;                                                    // +0x18
    long GetPeer(IMediaPosition**);                                  // 0x00CAD400
    long GetPeerSeeking(IMediaSeeking**);                            // 0x00CAD460
public:
    CPosPassThru(const unsigned short*, IUnknown*, long*, IPin*);
    ~CPosPassThru();                                                 // the same: 0x00CAF070, which the deleting destructor 0x00CAFCC0 calls
    long __stdcall QueryInterface(const GUID& riid, void** ppv);   // inline in the SDK; the row of its own is 0x00CAFC40
    unsigned long __stdcall AddRef();   // inline in the SDK; the row of its own is 0x00CAFC50
    unsigned long __stdcall Release();   // inline in the SDK; the row of its own is 0x00CAFC60
    virtual long GetMediaTime(LONGLONG*, LONGLONG*) { return (long)0x80004005L; }   // E_FAIL; slot 20, 0x00CAFC70
    long __stdcall NonDelegatingQueryInterface(const GUID&, void**);         // 0x00CAD380
    long __stdcall GetCapabilities(unsigned long*);                          // 0x00CAD4C0
    long __stdcall CheckCapabilities(unsigned long*);                        // 0x00CAD500
    long __stdcall SetTimeFormat(const GUID*);                               // 0x00CAD5C0
    long __stdcall GetTimeFormat(GUID*);                                     // 0x00CAD600
    long __stdcall IsUsingTimeFormat(const GUID*);                           // 0x00CAD640
    long __stdcall IsFormatSupported(const GUID*);                           // 0x00CAD540
    long __stdcall QueryPreferredFormat(GUID*);                              // 0x00CAD580
    long __stdcall ConvertTimeFormat(LONGLONG*, const GUID*, LONGLONG, const GUID*);        // 0x00CAD680
    long __stdcall SetPositions(LONGLONG*, unsigned long, LONGLONG*, unsigned long);        // 0x00CAD6D0
    long __stdcall GetPositions(LONGLONG*, LONGLONG*);                       // 0x00CAD720
    long __stdcall GetCurrentPosition(LONGLONG*);                            // 0x00CAF090
    long __stdcall GetStopPosition(LONGLONG*);                               // 0x00CAF0E0
    long __stdcall SetRate(double);                                          // 0x00CAD810
    long __stdcall GetRate(double*);                                         // 0x00CAD7D0
    long __stdcall GetDuration(LONGLONG*);                                   // 0x00CAF120
    long __stdcall GetAvailable(LONGLONG*, LONGLONG*);                       // 0x00CAD790
    long __stdcall GetPreroll(LONGLONG*);                                    // 0x00CAF160
    long __stdcall get_Duration(double*);                                    // 0x00CAD870
    long __stdcall put_CurrentPosition(double);                              // 0x00CAD8F0
    long __stdcall get_StopTime(double*);                                    // 0x00CAD930
    long __stdcall put_StopTime(double);                                     // 0x00CAD970
    long __stdcall get_PrerollTime(double*);                                 // 0x00CAD9C0
    long __stdcall put_PrerollTime(double);                                  // 0x00CADA00
    long __stdcall get_Rate(double*);                                        // 0x00CADA40
    long __stdcall put_Rate(double);                                         // 0x00CADA80
    long __stdcall get_CurrentPosition(double*);                             // 0x00CAD8B0
    long __stdcall CanSeekForward(long*);                                    // 0x00CADAE0
    long __stdcall CanSeekBackward(long*);                                   // 0x00CADB50
};
class CRendererPosPassThru : public CPosPassThru {
    CCritSec m_PositionLock;                                         // +0x1C
    LONGLONG m_StartMedia;                                           // +0x38
    LONGLONG m_EndMedia;                                             // +0x40
    int      m_bReset;                                               // +0x48
public:
    CRendererPosPassThru(const unsigned short*, IUnknown*, long*, IPin*);    // 0x00CAFCE0
    ~CRendererPosPassThru();                                                 // the same: 0x00CAFD90, which 0x00CAFD70 calls
    long RegisterMediaTime(IMediaSample*);                                   // 0x00CADC10
    long RegisterMediaTime(LONGLONG, LONGLONG);                              // 0x00CADCC0
    long GetMediaTime(LONGLONG*, LONGLONG*);                                 // slot 20, 0x00CADD00
    long ResetMediaTime();                                                   // 0x00CADDC0
    long EOS();                                                              // 0x00CADDF0
};
FABLE_STATIC_ASSERT(sizeof(CPosPassThru) == 0x1C);
FABLE_STATIC_ASSERT(sizeof(CRendererPosPassThru) == 0x50);
#endif // FABLE_ENGINE_CPOSPASSTHRU_H
