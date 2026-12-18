// Leaf: ?ForEach@PKCTRArray@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C327B0. Slot 13 at 012b4e80. Passes each slot address to the visitor, diagnosing null elements at source line 220. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation.
extern char* _afxPchNil;            // 0x0139C900
typedef void (__fastcall* PFNLOGSINK_00c327b0)(const char* text);
extern PFNLOGSINK_00c327b0 g_pfnLogSink_0143bb2c;   // 0x0143BB2C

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

struct PKCTRVisitor {
    virtual void Visit(void** slot);       // slot 0
};

struct PKCTRArray {
    void** m_pData;                        // +4
    long m_8;
    unsigned long m_count;                 // +0xc
    virtual void ForEach(void* visitor);
};

void PKCTRArray::ForEach(void* visitor)
{
    for (unsigned long i = 0; i < m_count; ++i) {
        if (m_pData[i] == 0) {
            {
                CString line;
                line << ".\\PKCTRArray.cpp" << "(" << 220L << ") : " << "Error: Null item" << "\n";
                if (g_pfnLogSink_0143bb2c)
                    g_pfnLogSink_0143bb2c(line.m_pchData);
            }
            CDebugBreak();
        }
        static_cast<PKCTRVisitor*>(visitor)->Visit(&m_pData[i]);
    }
}