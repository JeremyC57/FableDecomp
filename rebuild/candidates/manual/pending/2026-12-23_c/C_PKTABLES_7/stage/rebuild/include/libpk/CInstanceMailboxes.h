#ifndef FABLE_LIBPK_CINSTANCEMAILBOXES_H
#define FABLE_LIBPK_CINSTANCEMAILBOXES_H
// The mailboxes of libpk's CInstance (0x180 bytes, CInstance::Update 0x00C38D60), one per message type. Descriptive names (libpk has no PDB
// or RTTI): what Update does with the message. All have the same layout; the queue behind m_pQueue returns its count from slot 2.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CMessageQueue.h"
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
#include "libpk/PKCSemaphore.h"
#endif
struct CInstanceFinalMailbox {                                 // CInstance +0x0C
    PKCCriticalSection m_criticalSection;                      // +0x00
    CMessageQueue*     m_pQueue;                               // +0x18
    long GetCount();                                           // 0x00C393F0
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
    CInstanceFinalMailbox(CMessageQueue* queue, long maximum);    // 0x00C39290
    void* Receive(void* message);                                // 0x00C392F0
    PKCSemaphore m_semaphore;                                  // +0x1C
#endif
};
struct CInstanceFormatMailbox {                                // CInstance +0x40
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C395B0
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
    CInstanceFormatMailbox(CMessageQueue* queue, long maximum);    // 0x00C39450
    void* Receive(void* message);                                // 0x00C394B0
    PKCSemaphore m_semaphore;                                  // +0x1C
#endif
};
struct CInstanceFrameMailbox {                                 // CInstance +0x74
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C39770
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
    CInstanceFrameMailbox(CMessageQueue* queue, long maximum);    // 0x00C39610
    void* Receive(void* message);                                // 0x00C39670
    PKCSemaphore m_semaphore;                                  // +0x1C
#endif
};
struct CInstanceStartMailbox {                                 // CInstance +0xAC
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    long GetCount();                                           // 0x00C39930
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
    CInstanceStartMailbox(CMessageQueue* queue, long maximum);    // 0x00C397D0
    void* Receive(void* message);                                // 0x00C39830
    PKCSemaphore m_semaphore;                                  // +0x1C
#endif
};
#ifdef FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
struct CInstanceStopMailbox {                                  // CInstance +0xD8
    PKCCriticalSection m_criticalSection;
    CMessageQueue*     m_pQueue;
    CInstanceStopMailbox(CMessageQueue* queue, long maximum);    // 0x00C39990
    void* Receive(void* message);                                // 0x00C399F0
    long GetCount();                                             // 0x00C39AF0
    PKCSemaphore m_semaphore;                                  // +0x1C
};
#endif
#endif
