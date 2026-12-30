// CAIStateGroup_00c1df70::InitializeAndDispatch(firstBlock, blocks, size, dest) -- the twin of 0x00C32060 for whole blocks: asks the reader for them, waits for the answer, returns whether the read succeeded
// Leaf: ?InitializeAndDispatch@CAIStateGroup_00c1df70@@QAE_NPAX000@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1DF70, 211 bytes, thiscall, `ret 10h`; EH frame.
// Callees: the reply handler's constructor 0x00C1DD50, PKCMailbox<SFileReply>(queue, count) 0x00C1D9D0, CAudioFile::Read (slot 1), PKCMailbox<SFileReply>::Receive 0x00C1DA30,
//   ~CReplyMailbox 0x00C1DCE0. The callback with the class table 0x012B32CC is built in place.
#define FABLE_RETAIL_IUSERCALLBACK_NOVTABLE
#include "libpk/CAudioFile.h"
#include "libpk/CUserMailboxCallback.h"

struct CReplyHandler {                      // vtable 0x012B332C, 0x10 bytes
    virtual void Handle(void* message);     // slot 0  0x00C1DD70
    bool m_pending;                         // +0x04
    unsigned long m_field08;                // +0x08
    unsigned long m_field0C;                // +0x0C
    CReplyHandler();                        // 0x00C1DD50
};

struct CReplyMailbox {                      // 0x30 bytes
    CReplyHandler m_handler;                // +0x00
    PKCMailbox<SFileReply> m_mailbox;       // +0x10
    CReplyMailbox() : m_mailbox((PKCQueue<SFileReply>*)&m_handler, 1) { }
    ~CReplyMailbox();                       // 0x00C1DCE0
};

struct CAIStateGroup_00c1df70 {
    CAudioFile* m_pReader;
    bool InitializeAndDispatch(void* firstBlock, void* blocks, void* size, void* dest);
};

bool CAIStateGroup_00c1df70::InitializeAndDispatch(void* firstBlock, void* blocks, void* size, void* dest)
{
    CReplyMailbox wait;
    CUserMailboxCallback callback(&wait.m_mailbox, m_pReader);
    if (!m_pReader->Read((unsigned long)firstBlock, (long)blocks, size, dest, 0, &callback))
        return false;
    SFileReply reply = wait.m_mailbox.Receive();
    return reply.m_bSuccess;
}
