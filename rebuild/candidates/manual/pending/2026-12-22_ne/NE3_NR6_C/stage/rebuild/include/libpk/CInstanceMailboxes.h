#ifndef FABLE_LIBPK_CINSTANCEMAILBOXES_H
#define FABLE_LIBPK_CINSTANCEMAILBOXES_H
// The mailboxes of libpk's CInstance (0x180 bytes, CInstance::Update 0x00C38D60), one per message type. Descriptive names (libpk has no PDB
// or RTTI): what Update does with the message. All have the same layout; the queue behind m_pQueue returns its count from slot 2.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CMessageQueue.h"
struct CInstanceFinalMailbox {                                 // CInstance +0x0C
    PKCCriticalSection m_criticalSection;                      // +0x00
    CMessageQueue*     m_pQueue;                               // +0x18
    long GetCount();                                           // 0x00C393F0
};
struct CInstanceFormatMailbox {                                // CInstance +0x40
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C395B0
};
struct CInstanceFrameMailbox {                                 // CInstance +0x74
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C39770
};
struct CInstanceStartMailbox {                                 // CInstance +0xAC
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C39930
};
#endif
