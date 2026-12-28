// PKRACMasterObject::Finalise() -- no more reads follow: false when none was sent (the object is deleted), else true; complete at once when all have come back
// Leaf: ?Finalise@PKRACMasterObject@@QAE_NXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4CD80, 290 bytes; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0, Complete 0x00C4C440, ~PKRACMasterObject 0x00C4C370, operator delete. Only caller: CAudioFile::ReadRemote 0x00C3BF30.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

bool PKRACMasterObject::Finalise()
{
    PKCProtectionInstance lock(&Section);
    if (Finalised) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 41L << ") : " << "Dependancy already finalised - this could be a dead object!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Finalised = true;
    if (NoSent == 0) {
        delete this;
        return false;
    }
    if (NoSent == NoReceived)
        Complete();
    return true;
}
