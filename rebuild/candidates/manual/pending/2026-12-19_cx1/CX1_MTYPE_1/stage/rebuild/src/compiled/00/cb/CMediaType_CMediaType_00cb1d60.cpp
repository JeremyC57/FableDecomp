// CMediaType::CMediaType(const AM_MEDIA_TYPE& rt, long* phr) -- DirectShow mtype.cpp: construct by CopyMediaType(this, &rt), storing a failure HRESULT through phr when given
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/mtype.cpp) ??0CMediaType@@QAE@ABU_AMMediaType@@PAJ@Z -- 34 bytes verified against Fable.exe 0x00CB1D60
// Leaf: ??0CMediaType@@QAE@ABU_AMMediaType@@PAJ@Z
// Names (CX1 CX1_MTYPE_1): the struct tag is strmif.h's _AMMediaType, which VC7.1 mangles (the vendor-proof line above); the landed
//   row spelled the tag AM_MEDIA_TYPE, a mangling retail never had.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB1D60, 34 bytes. __fastcall constructor, `ret 8`, returns this.
// Library: DirectShow base classes (strmbase mtype.cpp). The manifest label "COM_CopyVariantSafe" is descriptive.
// Callee: CopyMediaType @ 0x00CB1BD0 (WINAPI, `push &rt ; push this`, callee-clean).
// Shape: `HRESULT hr = CopyMediaType(this, &rt); if (FAILED(hr) && (NULL != phr)) *phr = hr;` -- FAILED is the `jge`.
struct IUnknown_mt {
    virtual long __stdcall QueryInterface(const void* iid, void** object);   // slot 0
    virtual unsigned long __stdcall AddRef();                                // slot 1 (+0x04)
    virtual unsigned long __stdcall Release();                               // slot 2 (+0x08)
};

struct GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };

// AM_MEDIA_TYPE (strmif.h `typedef struct _AMMediaType {...} AM_MEDIA_TYPE`), 0x48 bytes.
typedef struct _AMMediaType {   // strmif.h: VC7.1 mangles the tag _AMMediaType (every vendor-proof line spells it so)
    GUID           majortype;                       // +0x00
    GUID           subtype;                         // +0x10
    int            bFixedSizeSamples;               // +0x20
    int            bTemporalCompression;            // +0x24
    unsigned long  lSampleSize;                     // +0x28
    GUID           formattype;                      // +0x2c
    IUnknown_mt*   pUnk;                            // +0x3c
    unsigned long  cbFormat;                        // +0x40
    unsigned char* pbFormat;                        // +0x44
} AM_MEDIA_TYPE;

long __stdcall CopyMediaType(AM_MEDIA_TYPE* pmtTarget, const AM_MEDIA_TYPE* pmtSource);   // 0x00CB1BD0

class CMediaType : public AM_MEDIA_TYPE {
public:
    CMediaType(const AM_MEDIA_TYPE& rt, long* phr = 0);
};

CMediaType::CMediaType(const AM_MEDIA_TYPE& rt, long* phr)
{
    long hr = CopyMediaType(this, &rt);
    if ((hr < 0) && (0 != phr)) {
        *phr = hr;
    }
}