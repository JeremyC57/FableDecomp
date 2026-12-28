// PKRACMasterObject::ReceiveObject(bool success) -- a read has come back; the last one of a finalised object completes it
// Leaf: ?ReceiveObject@PKRACMasterObject@@QAEX_N@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C7A0, 257 bytes, `ret 4`; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0, Complete 0x00C4C440. Callers: PKRASlaveObject::OnComplete 0x00C62E40 and PKRASlaveObject_Local::OnComplete 0x00C62C30.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

void PKRACMasterObject::ReceiveObject(bool success)
{
    PKCProtectionInstance lock(&Section);
    if (!(NoReceived < NoSent)) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 79L << ") : " << "No room for this received object... sniff sniff" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (!success)
        ++NoFailures;
    if (NoSent == ++NoReceived) {
        if (Finalised)
            Complete();
    }
}
