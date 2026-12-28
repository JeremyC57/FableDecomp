// CUserMailboxCallback::ReplyToUser(bool success, void* context) -- post the answer of a read to the mailbox of the waiting thread; report when it cannot be posted
// Leaf: ?ReplyToUser@CUserMailboxCallback@@UAEX_NPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1DB60, 209 bytes, thiscall, `ret 8`; built under /EHsc. Slot 0 of the class table 0x012B32CC.
// Name: descriptive (libpk stands in no PDB): the class and the slot as in the landed 0x00C32060, which builds the object.
// Callees: PKCMailbox<SFileReply>::Send 0x00C1DC40; of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/CUserMailboxCallback.h"

void CUserMailboxCallback::ReplyToUser(bool success, void* context)
{
    SFileReply reply;
    reply.m_bSuccess = success;
    reply.m_value = (long)context;
    if (PMailbox->Send(&reply)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCASyncFileReader.h" << "(" << 41L << ") : " << "Cannot reply to the user mailbox" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
