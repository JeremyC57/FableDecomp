// Leaf: ?GetMediaTime@CRendererPosPassThru@@UAEJPA_J0@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00CADD00. Verified 179-byte method. Under the position lock, fails on reset and converts the current start and optional end with ConvertTimeFormat (slot 13).
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?GetMediaTime@CRendererPosPassThru@@UAEJPA_J0@Z -- 179 bytes verified against Fable.exe 0x00CADD00
// Format: 0x012AA3F4 holds {7B785574-8C82-11CF-BC0C-00AA00AC74F6}, uuids.h's TIME_FORMAT_MEDIA_TIME (the text had the string "ExecuteTask" there).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CBaseVideoRenderer.h"      // CCritSec, CAutoLock (wxutil.h)

extern "C" const GUID TIME_FORMAT_MEDIA_TIME;                    // 0x012AA3F4 (uuids.h)

struct CRendererPosPassThru {               // ctlutil.h; IMediaSeeking's slots up to ConvertTimeFormat, the other bases are only spanned
    virtual void __stdcall v00(); virtual void __stdcall v01(); virtual void __stdcall v02(); virtual void __stdcall v03();
    virtual void __stdcall v04(); virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12();
    virtual long __stdcall ConvertTimeFormat(LONGLONG* pTarget, const GUID* pTargetFormat, LONGLONG Source, const GUID* pSourceFormat);   // slot 13
    unsigned char _pad[0x14];               // +0x08 (the vfptr is padded to the 8-byte alignment)
    CCritSec m_PositionLock;                // +0x1c
    LONGLONG m_StartMedia;                  // +0x38
    LONGLONG m_EndMedia;                    // +0x40
    int m_bReset;                           // +0x48
    virtual long GetMediaTime(LONGLONG* pStartTime, LONGLONG* pEndTime);
};

long CRendererPosPassThru::GetMediaTime(LONGLONG* pStartTime, LONGLONG* pEndTime)
{
    CAutoLock PassThruLock(&m_PositionLock);
    if (m_bReset == 1)
        return 0x80004005;                  // E_FAIL
    long hr = ConvertTimeFormat(pStartTime, 0, m_StartMedia, &TIME_FORMAT_MEDIA_TIME);
    if (pEndTime && hr >= 0)
        hr = ConvertTimeFormat(pEndTime, 0, m_EndMedia, &TIME_FORMAT_MEDIA_TIME);
    return hr;
}
