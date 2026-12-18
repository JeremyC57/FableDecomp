// PKCTRMorphable::ForEach forwards slot 13 of the retail table at 0x012B2DEC.
// Leaf: ?ForEach@PKCTRMorphable@@UAEXPAX@Z
// Flags: /EHsc
// The diagnostic at PKCTRMorphable.cpp line 128 precedes the call on the implementation at +4.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCTRMorphable.h"

extern char* _afxPchNil;
typedef void (__fastcall* AssertHook)(const char*);
extern AssertHook g_pfnAssertHook;

class CString {
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();
    CString& __fastcall operator<<(const char*);
    CString& __fastcall operator<<(long);
};

struct CDebugBreak { CDebugBreak(); };

void PKCTRMorphable::ForEach(void* visitor)
{
    if (!Implementation) {
        {
            CString text;
            text << ".\\PKCTRMorphable.cpp" << "(" << 128L << ") : " << "Error: NULL implimentation" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(text.m_pchData);
        }
        CDebugBreak();
    }
    Implementation->ForEach(visitor);
}
