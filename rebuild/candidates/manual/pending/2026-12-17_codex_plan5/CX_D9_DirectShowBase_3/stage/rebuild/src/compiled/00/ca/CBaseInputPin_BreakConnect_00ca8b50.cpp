// Leaf: ?BreakConnect@CBaseInputPin@@UAEJXZ
// Retail 0x00CA8B50. Verified 49-byte SDK body. Decommits the allocator then releases and clears it, propagating a failing HRESULT.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?BreakConnect@CBaseInputPin@@UAEJXZ -- 49 bytes verified against Fable.exe 0x00CA8B50
typedef long HRESULT_T;
struct IMemAllocatorLike {                         // IUnknown + IMemAllocator slots
    virtual HRESULT_T __stdcall QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;                 // slot 2 (+0x08)
    virtual HRESULT_T __stdcall SetProperties(void* request, void* actual) = 0;
    virtual HRESULT_T __stdcall GetProperties(void* props) = 0;
    virtual HRESULT_T __stdcall Commit() = 0;
    virtual HRESULT_T __stdcall Decommit() = 0;                    // slot 6 (+0x18)
};
// DirectShow CBaseInputPin: the CBasePin part (CUnknown, IPin, IQualityControl, name, connection, media type,
// times, ...) and the IMemInputPin vptr fill the first 0x9c bytes; only the allocator pointer is touched here.
class CBaseInputPin {
    unsigned char      _base[0x98];                // +0x00 (CBasePin + IMemInputPin)
protected:
    IMemAllocatorLike* m_pAllocator;               // +0x9c
public:
    virtual HRESULT_T BreakConnect();
};
HRESULT_T CBaseInputPin::BreakConnect()
{
    if (m_pAllocator) {
        HRESULT_T hr = m_pAllocator->Decommit();
        if (hr < 0)
            return hr;
        m_pAllocator->Release();
        m_pAllocator = 0;
    }
    return 0;
}