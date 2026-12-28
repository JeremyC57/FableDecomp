// CRemoteLoader::LoadDataFromRemote(unsigned long offset, unsigned long size, void* dest) -- synchronous read over the async file reader: posts the request with a user-mailbox reply callback, then waits on the local mailbox for the completion flag
// Leaf: ?LoadDataFromRemote@CRemoteLoader@@QAE_NKKPAX@Z
// Vendor naming wave V1 (one address, one name): 0x00C1DCE0 ??1CReplyMailbox@@QAE@XZ (was ??1CSyncWait@@QAE@XZ)
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32060, 206 bytes, __fastcall `ret 0Ch`, al = the reply flag (0 when the request
//   is refused). Descriptive name (no PDB covers this library; the catalog's `CResourceContainer_LoadDataFromRemote`
//   is kept). Caller: CMemoryStream::CMemoryStream 0x00C31F60 (this chunk).
// Callees (landed): the reply handler's constructor 0x00C1DD50 (vtable 0x012B332C, filed as InitStateGroup), the mailbox
//   constructor 0x00C1D9D0 (handler at +0x18, event at +0x1C), PKCMailbox<SFileReply>::Receive 0x00C1DA30 (waits, then takes
//   the reply through the handler's slot 0), the wait object's destructor 0x00C1DCE0 (EH state 0); the user-mailbox callback's slot 0
//   is ReplyToUser 0x00C1DB60 (PKCASyncFileReader.h); the request is CAudioFile::ReadRemote 0x00C3BF30 (`ret 14h`).
// Shape: the wait object is one 0x30-byte local (handler + mailbox) whose inline constructor makes both calls before
//   state 0; the 12-byte callback {vtable 0x012B32CC, mailbox, reader} is built inline with no destructor; the reply
//   is the 8-byte {flag, message} record the handler's slot 0 copies out (a lone bool local packs into 4 bytes).
#define FABLE_RETAIL_CAUDIOFILE_READREMOTE
#include "libpk/CAudioFile.h"
#include "libpk/CUserMailboxCallback.h"

struct CReplyHandler {                      // vtable 0x012B332C, 0x10 bytes
    virtual void Handle(void* message);     // slot 0  0x00C1DD70
    bool m_pending;                         // +0x04
    unsigned long m_field08;                // +0x08
    unsigned long m_field0C;                // +0x0C
    CReplyHandler();                        // 0x00C1DD50
};

struct CReplyMailbox {                          // 0x30 bytes
    CReplyHandler m_handler;                // +0x00
    PKCMailbox<SFileReply> m_mailbox;       // +0x10
    CReplyMailbox() : m_mailbox((PKCQueue<SFileReply>*)&m_handler, 1) { }
    ~CReplyMailbox();                           // 0x00C1DCE0
};

struct CRemoteLoader {
    CAudioFile* m_pReader;
    bool LoadDataFromRemote(unsigned long offset, unsigned long size, void* dest);
};

bool CRemoteLoader::LoadDataFromRemote(unsigned long offset, unsigned long size, void* dest)
{
    CReplyMailbox wait;
    CUserMailboxCallback callback(&wait.m_mailbox, m_pReader);
    if (!m_pReader->ReadRemote(offset, size, dest, 0, &callback))
        return false;
    SFileReply reply = wait.m_mailbox.Receive();
    return reply.m_bSuccess;
}