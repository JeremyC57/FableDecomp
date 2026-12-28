// PKRACMasterObject::~PKRACMasterObject() -- report an object that was never finalised; then the section is destroyed
// Leaf: ??1PKRACMasterObject@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C370, 204 bytes; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callee: ~PKCCriticalSection 0x00C1C820.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

PKRACMasterObject::~PKRACMasterObject()
{
    if (!Finalised) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 8L << ") : " << "If it was not finalised, then how did I get here?" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
