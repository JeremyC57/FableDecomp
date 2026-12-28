#ifndef FABLE_LIBPK_CUSERMAILBOXCALLBACK_H
#define FABLE_LIBPK_CUSERMAILBOXCALLBACK_H
// The callback of a read that somebody waits for: it posts the answer to the mailbox of the waiting thread. Class table 0x012B32CC, one slot; 0x00C32060 and
// 0x00C1DF70 build one on the stack. Its error message names "libpk\PKCASyncFileReader.h", so the original wrote it in that header. Descriptive names.
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#endif
#include "libpk/PKCMailbox.h"
#include "libpk/IUserCallback.h"
class CAudioFile;
struct SFileReply {                                                          // what 0x00C1DB60 posts
    SFileReply() : m_bSuccess(true), m_value(0) { }                          // the constructor of the reply queue 0x00C1DD50 has it in place
    bool m_bSuccess;                                                         // +0x00
    long m_value;                                                            // +0x04
};
struct CUserMailboxCallback : IUserCallback {
    CUserMailboxCallback(PKCMailbox<SFileReply>* mailbox, CAudioFile* reader) : PMailbox(mailbox), PReader(reader) { }
    virtual void ReplyToUser(bool success, void* context);                   // slot 0, 0x00C1DB60
    PKCMailbox<SFileReply>* PMailbox;                                        // +0x04
    CAudioFile*             PReader;                                         // +0x08
};
#endif // FABLE_LIBPK_CUSERMAILBOXCALLBACK_H
