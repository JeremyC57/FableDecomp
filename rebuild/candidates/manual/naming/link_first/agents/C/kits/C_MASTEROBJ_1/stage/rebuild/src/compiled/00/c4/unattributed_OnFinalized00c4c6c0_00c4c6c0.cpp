// PKRACMasterObject::AddSent() -- count a read that was started
// Leaf: ?AddSent@PKRACMasterObject@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C6C0, 220 bytes; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0. Callers: ReadPart 0x00C4C8B0 and ReadBlocks 0x00C4CAB0.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

void PKRACMasterObject::AddSent()
{
    PKCProtectionInstance lock(&Section);
    if (Finalised) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 71L << ") : " << "Dependancy finalised... this could be a dead object..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    ++NoSent;
}
