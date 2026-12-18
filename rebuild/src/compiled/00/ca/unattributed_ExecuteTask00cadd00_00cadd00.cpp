// Leaf: ?GetMediaTime@CRendererPosPassThru@@UAEJPA_J0@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00CADD00. Verified 179-byte method. Under the position lock, fails on reset and converts the current start and optional end using the same virtual conversion slot.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ?GetMediaTime@CRendererPosPassThru@@UAEJPA_J0@Z -- 179 bytes verified against Fable.exe 0x00CADD00
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CSectionLock_00cadd00 {             // scoped critical-section holder
    void* m_pSection;
    CSectionLock_00cadd00(void* section) : m_pSection(section) { EnterCriticalSection(m_pSection); }
    ~CSectionLock_00cadd00() { LeaveCriticalSection(m_pSection); }
};

struct CRendererPosPassThru {
    virtual void __stdcall v00(); virtual void __stdcall v01(); virtual void __stdcall v02(); virtual void __stdcall v03();
    virtual void __stdcall v04(); virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12();
    virtual long __stdcall ConvertTimeFormat(void* task, long mode, void* first, void* second, const char* tag);   // slot 13
    unsigned char _pad[0x18];
    unsigned char m_section[0x18];         // +0x1c
    long m_34;
    void* m_firstA;                        // +0x38
    void* m_firstB;                        // +0x3c
    void* m_secondA;                       // +0x40
    void* m_secondB;                       // +0x44
    long m_state;                          // +0x48
    virtual long GetMediaTime(__int64* a, __int64* b);
};

long CRendererPosPassThru::GetMediaTime(__int64* a, __int64* b)
{
    CSectionLock_00cadd00 lock(m_section);
    if (m_state == 1)
        return 0x80004005;
    long result = ConvertTimeFormat(a, 0, m_firstA, m_firstB, "ExecuteTask");
    if (b && result >= 0)
        result = ConvertTimeFormat(b, 0, m_secondA, m_secondB, "ExecuteTask");
    return result;
}