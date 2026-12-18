// Flags: /EHsc
// Leaf: ?Add@PKCTRArray@@UAEXPAX0@Z
// Retail 0x00C32CD0. PKCTRArray::Add. Slot 5 at 012b4e80. Inserts a new value at its sorted position. The declaration follows libpk/PKCTRList.h.
extern char* _afxPchNil;                          // 0x0139C900 (the shared empty string data)
typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;           // 0x0143BB2C

class CString {                                 // the libpk MFC-style string: one word
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                                         // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);         // 0x00C0DF00
};
struct CDebugBreak {                            // empty temporary whose constructor breaks into the debugger
    CDebugBreak();                              // 0x00C16750
};

class CUnprovenArrayComparator {          // the landed Find model (four pure comparison slots + virtual dtor)
public:
    virtual int EqualValue(const void*, const void*) = 0;
    virtual int LessValue(const void*, const void*) = 0;
    virtual int EqualKey(const void*, const void*) = 0;
    virtual int LessKey(const void*, const void*) = 0;
    virtual ~CUnprovenArrayComparator() {}
};

// libpk PKCTRArray.cpp (no PDB): vtable 0x012B4E80, entry block +0x04, capacity +0x08, count +0x0C (landed GetFirst /
// Find / ResizeAllocation 0x00C32950).
class PKCTRArray {
public:
    void**       Entries;                   // +0x04
    unsigned int Capacity;                  // +0x08
    unsigned int Count;                     // +0x0C
    virtual void Add(void* owner, void* value);   // slot 5 (0x00C32CD0)
    int FindValueIndex(CUnprovenArrayComparator* comparator, const void* key, int* found);   // 0x00C32160
    void ResizeAllocation(long extra);      // 0x00C32950
};

// Same-TU body of 0x00C32160 (the landed Find model), context only.
#pragma auto_inline(off)
int PKCTRArray::FindValueIndex(CUnprovenArrayComparator* cmp, const void* key, int* found)
{
    if (Count == 0) { *found = 0; return 0; }
    int low = 0, high = (int)Count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (cmp->EqualValue(key, Entries[mid])) { *found = 1; return mid; }
        if (cmp->LessValue(key, Entries[mid])) high = mid - 1; else low = mid + 1;
    }
    *found = 0;
    int mid = (low + high) / 2;
    return cmp->LessValue(key, Entries[mid]) ? mid : mid + 1;
}
#pragma auto_inline(on)

void PKCTRArray::Add(void* owner, void* value)
{
    CUnprovenArrayComparator* comparator = static_cast<CUnprovenArrayComparator*>(owner);
    if (value == 0) {
        {
            CString line;
            line << ".\\PKCTRArray.cpp" << "(" << 131L << ") : " << "Error: NULL object" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    int found;
    int index = FindValueIndex(comparator, value, &found);
    if (found) {
        {
            CString line;
            line << ".\\PKCTRArray.cpp" << "(" << 134L << ") : " << "Error: this object already exists..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (Capacity - Count == 0)
        ResizeAllocation(1);
    if (Capacity - Count < 1) {
        {
            CString line;
            line << ".\\PKCTRArray.cpp" << "(" << 139L << ") : " << "Error: Growing did not work?" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (Count != 0) {
        for (int i = (int)Count - 1; i >= index; --i)
            Entries[i + 1] = Entries[i];
    }
    Entries[index] = value;
    ++Count;
}