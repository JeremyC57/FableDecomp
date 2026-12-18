// Flags: /EHsc
// Leaf: ?Remove@PKCTRArray@@UAEXPAX0@Z
// Retail 0x00C322E0. PKCTRArray::Remove. Slot 6 at 012b4e80. Searches by value and removes the matching entry. The declaration follows libpk/PKCTRList.h.
class CString { public:
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text); // 0x00C0DEC0
    CString& __fastcall operator<<(long value);       // 0x00C0DF00
    ~CString();                                       // 0x00C0BA40
};
struct CDebugBreak { CDebugBreak(); };                     // 0x00C16750
extern char* _afxPchNil;                               // 0x0139C900
extern void (__fastcall* g_pfnErrorReport)(const char*);   // 0x0143BB2C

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
    virtual void Remove(void* owner, void* value);   // slot 6 (0x00C322E0)
    int FindValueIndex(CUnprovenArrayComparator* comparator, const void* key, int* found);   // 0x00C32160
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

void PKCTRArray::Remove(void* owner, void* value)
{
    CUnprovenArrayComparator* comparator = static_cast<CUnprovenArrayComparator*>(owner);
    if (value == 0) {
        {
            CString s(_afxPchNil);
            s << ".\\PKCTRArray.cpp" << "(" << 154 << ") : " << "Error: NULL object" << "\n";
            if (g_pfnErrorReport)
                g_pfnErrorReport(s.m_pBuffer);
        }
        CDebugBreak();
    }
    int found;
    int index = FindValueIndex(comparator, value, &found);
    if (!found) {
        {
            CString s(_afxPchNil);
            s << ".\\PKCTRArray.cpp" << "(" << 157 << ") : " << "Error: Could not find this object..." << "\n";
            if (g_pfnErrorReport)
                g_pfnErrorReport(s.m_pBuffer);
        }
        CDebugBreak();
    }
    for (unsigned int i = index; i < Count - 1; ++i)
        Entries[i] = Entries[i + 1];
    --Count;
}