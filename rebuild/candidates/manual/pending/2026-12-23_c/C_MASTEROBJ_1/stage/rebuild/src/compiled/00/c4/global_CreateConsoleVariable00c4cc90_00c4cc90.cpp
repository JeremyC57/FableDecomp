// PKRACMasterObject::Create(IUserCallback* callback, unsigned long context) -- a new master object
// Leaf: ?Create@PKRACMasterObject@@SIPAV1@PAUIUserCallback@@K@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4CC90, 233 bytes, __fastcall; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: operator new (0x30 bytes), the constructor 0x00C4C2F0. Only caller: CAudioFile::ReadRemote 0x00C3BF30.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"

PKRACMasterObject* FABLE_FASTCALL PKRACMasterObject::Create(IUserCallback* callback, unsigned long context)
{
    PKRACMasterObject* object = new PKRACMasterObject(callback, context);
    if (!object) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 146L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return object;
}
