// Leaf: ?GetItemByIndex@PKCTRArray@@UAEPAXJ@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C324F0. Slot 9 at 012b4e80. Checks the index against the count at +0xc and diagnoses a null element at source line 190. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation.
extern char* _afxPchNil;            // 0x0139C900
typedef void (__fastcall* PFNLOGSINK_00c324f0)(const char* text);
extern PFNLOGSINK_00c324f0 g_pfnLogSink_0143bb2c;   // 0x0143BB2C

class CString { public:                  // MFC-style string: one word, the shared empty data for the default constructor
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                       // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);   // 0x00C0DF00
};

struct CDebugBreak {                   // empty temporary (a debug-break helper): lands on a dead frame byte (here the argument slot)
    CDebugBreak();                         // 0x00C16750
};

struct PKCTRArray {
    void** m_pData;                        // +4
    long m_8;
    unsigned long m_count;                 // +0xc
    virtual void* GetItemByIndex(long index);
};

void* PKCTRArray::GetItemByIndex(long index)
{
    if (static_cast<unsigned long>(index) >= m_count)
        return 0;
    if (m_pData[index] == 0) {
        {
            CString line;
            line << ".\\PKCTRArray.cpp" << "(" << 190L << ") : " << "Error: Null item" << "\n";
            if (g_pfnLogSink_0143bb2c)
                g_pfnLogSink_0143bb2c(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pData[index];
}