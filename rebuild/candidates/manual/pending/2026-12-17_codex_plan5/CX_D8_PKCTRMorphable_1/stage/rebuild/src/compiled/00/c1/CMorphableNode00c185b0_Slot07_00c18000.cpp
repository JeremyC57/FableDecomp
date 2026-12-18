// PKCTRMorphable::Find forwards slot 7 of the retail table at 0x012B2DEC.
// Leaf: ?Find@PKCTRMorphable@@UAEPAXPAXPBX@Z
// Flags: /EHsc
// The diagnostic at PKCTRMorphable.cpp line 92 precedes the call on the implementation at +4.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCTRMorphable.h"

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

void* PKCTRMorphable::Find(void* comparator, const void* item)
{
    if (Implementation == 0) {
        {
            CString s(_afxPchNil);
            s << ".\\PKCTRMorphable.cpp" << "(" << 92 << ") : " << "Error: NULL implimentation" << "\n";
            if (g_pfnErrorReport)
                g_pfnErrorReport(s.m_pBuffer);
        }
        CDebugBreak();
    }
    return Implementation->Find(comparator, item);
}
