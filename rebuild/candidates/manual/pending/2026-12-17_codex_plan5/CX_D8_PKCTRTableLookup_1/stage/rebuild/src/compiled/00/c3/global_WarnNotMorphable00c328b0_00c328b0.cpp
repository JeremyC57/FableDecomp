// Leaf: ?MorphToTree@PKCTRArray@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C328B0. Slot 3 at 012b4e80. Reports the unsupported tree conversion at source line 24. The paired slot 2 is the array no-op at 00c32150. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation.
class PKCTRArray {
public:
    virtual void MorphToTree(void*);
};

class CString { public:                 // one word: the shared buffer
    void* m_pBuffer;
    CString(void* buffer) : m_pBuffer(buffer) { }
    ~CString();                  // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);   // 0x00C0DF00
};

typedef void (__fastcall* PFNLOGSINK_00c328b0)(void* buffer);
extern char* _afxPchNil;         // 0x0139C900
extern PFNLOGSINK_00c328b0 g_pfnLogSink_0143bb2c;   // 0x0143BB2C

void PKCTRArray::MorphToTree(void* unused)
{
    CString line(_afxPchNil);
    line << ".\\PKCTRArray.cpp" << "(" << 24L << ") : " << "Warning: This object is not morphable" << "\n";
    if (g_pfnLogSink_0143bb2c)
        g_pfnLogSink_0143bb2c(line.m_pBuffer);
}