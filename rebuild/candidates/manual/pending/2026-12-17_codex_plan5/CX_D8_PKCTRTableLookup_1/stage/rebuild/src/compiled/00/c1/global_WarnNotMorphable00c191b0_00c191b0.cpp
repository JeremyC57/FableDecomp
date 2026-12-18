// Leaf: ?MorphToArray@PKCTRRedblackTree@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C191B0. Slot 2 at 012b2f0c. Reports the unsupported array conversion at PKCTRRedblackTree.cpp line 18. Slot 3 is the tree no-op at 00c18a60. PKCTRRedblackTree.h declares this conversion in slot 2.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRRedblackTree.h"

class CString { public:                 // one word: the shared buffer
    void* m_pBuffer;
    CString(void* buffer) : m_pBuffer(buffer) { }
    ~CString();                  // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);   // 0x00C0DF00
};

typedef void (__fastcall* PFNLOGSINK_00c191b0)(void* buffer);
extern char* _afxPchNil;         // 0x0139C900
extern PFNLOGSINK_00c191b0 g_pfnLogSink_0143bb2c;   // 0x0143BB2C

void PKCTRRedblackTree::MorphToArray(void* unused)
{
    CString line(_afxPchNil);
    line << ".\\PKCTRRedblackTree.cpp" << "(" << 18L << ") : " << "Warning: This object is not morphable" << "\n";
    if (g_pfnLogSink_0143bb2c)
        g_pfnLogSink_0143bb2c(line.m_pBuffer);
}