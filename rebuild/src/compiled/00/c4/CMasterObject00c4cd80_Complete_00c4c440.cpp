// PKRACMasterObject::Complete() -- check the state, then tell the user whether every read came back without a failure
// Leaf: ?Complete@PKRACMasterObject@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C440, 625 bytes; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0; IUserCallback::ReplyToUser, slot 0.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

void PKRACMasterObject::Complete()
{
    PKCProtectionInstance lock(&Section);
    if (NoSent <= 0) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 29L << ") : " << "No objects have been sent.... deeeerrrr" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (NoSent != NoReceived) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 30L << ") : " << "There are still objects out there..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (PCallback == 0) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 31L << ") : " << "Null callback" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (!Finalised) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 32L << ") : " << "Dependancy list still being created..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    PCallback->ReplyToUser(NoFailures == 0, (void*)Context);
}
