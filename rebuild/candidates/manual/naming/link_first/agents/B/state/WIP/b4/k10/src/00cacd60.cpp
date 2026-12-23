// CBaseDispatch::~CBaseDispatch() -- strmbase ctlutil.cpp: release the cached type information
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ??1CBaseDispatch@@QAE@XZ -- 13 bytes verified against Fable.exe 0x00CACD60
// Leaf: ??1CBaseDispatch@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CACD60, 13 bytes. Called by the unwind funclet 0x012171F3 of CDeferredCommand's constructor 0x00CAF230, which
//   already uses this name. Byte twins (each its own function): CTexture 0x009F9F70, ~QzCComPtr<IPinConnection> 0x00CAA6E0.
struct ITypeInfo {                              // oaidl.h; only the IUnknown slots
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
class CBaseDispatch {                           // ctlutil.h
    ITypeInfo* m_pti;                           // +0x00
public:
    ~CBaseDispatch();
};
CBaseDispatch::~CBaseDispatch()
{
    if (m_pti)
        m_pti->Release();
}
