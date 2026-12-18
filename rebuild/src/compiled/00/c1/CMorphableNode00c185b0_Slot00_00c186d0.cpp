// PKCTRMorphable::IsArray forwards slot 0 of the retail table at 0x012B2DEC.
// Leaf: ?IsArray@PKCTRMorphable@@UAEHXZ
// Flags: /EHsc
// The diagnostic at PKCTRMorphable.cpp line 26 precedes the call on the implementation at +4.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCTRMorphable.h"

extern char* _afxPchNil;                                  // 0x0139C900 (the empty string)
typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;                      // 0x0143BB2C

class CString {                                            // the libpk MFC-style string: one word
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                                            // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);      // 0x00C0DEC0
    CString& __fastcall operator<<(long value);            // 0x00C0DF00
};

struct CDebugBreak {                                       // empty temporary whose constructor breaks into the debugger
    CDebugBreak();                                         // 0x00C16750
};

int PKCTRMorphable::IsArray()
{
    if (Implementation == 0) {
        {
            CString s;
            s << ".\\PKCTRMorphable.cpp" << "(" << 26 << ") : " << "Error: NULL implimentation" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    return Implementation->IsArray();
}
