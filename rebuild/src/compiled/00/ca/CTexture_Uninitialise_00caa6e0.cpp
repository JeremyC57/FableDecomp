// QzCComPtr<IPinConnection>::~QzCComPtr() -- strmbase wxutil.h: release the interface
// Leaf: ??1?$QzCComPtr@UIPinConnection@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAA6E0, 13 bytes. Called by the unwind funclet 0x01216FE0 only, which already uses this name.
// Name: the vendor object amfilter.obj holds the function with these bytes. Byte twins (each its own function): CTexture 0x009F9F70, ~CBaseDispatch 0x00CACD60.
struct IPinConnection {                         // strmif.h; only the IUnknown slots
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
template <class T> class QzCComPtr {            // wxutil.h
public:
    ~QzCComPtr() { if (p) p->Release(); }
    T* p;
};
template class QzCComPtr<IPinConnection>;
