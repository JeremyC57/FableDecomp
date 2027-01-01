#if defined(FABLE_RETAIL_PKCMAILBOX_TEMPLATE) && !defined(FABLE_LIBPK_PKCMAILBOX_TEMPLATE_H)
#define FABLE_LIBPK_PKCMAILBOX_TEMPLATE_H
// PKCMailbox<T> -- a thread-safe front of a PKCQueue<T>. Identity: Receive's trace string names the file ("...\\libpk\\PKCMailbox.h",
//   line 63, "the queue is out of step with the mailbox handler"); one body shape per item type. Names descriptive (no PDB, no RTTI).
//   The destructor is the compiler's own: retail expands it in the owner's destructor and keeps one copy for the unwind code.
// This and the untyped PKCMailbox below (one instance under its older model) cannot meet in one unit.
#include "libpk/PKCCriticalSection.h"
#include "libpk/PKCSemaphore.h"
#include "libpk/PKCStaticQueue.h"
template<class T> class PKCMailbox {            // 0x20 bytes
public:
    PKCMailbox(PKCQueue<T>* queue, long capacity);
    T Receive();                                // waits for an item and takes it
    long Send(const T* item);                   // 1 when the queue is full, else 0
    long GetCount();
    PKCCriticalSection m_lock;                  // +0x00
    PKCQueue<T>* m_pQueue;                      // +0x18
    PKCSemaphore m_available;                   // +0x1c counts the queued items
};
#ifdef FABLE_RETAIL_PKCMAILBOX_BODIES
// Opt-in: the bodies. They belong in this file: the trace text of Receive names libpk\PKCMailbox.h, line 63. Receive needs the complete item type and /EHsc.
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#ifndef FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#endif
#ifndef FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#endif
#include "engine/CString.h"
#include "libpk/PKCProtectionInstance.h"
template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity)
    : m_lock(), m_pQueue(queue), m_available(0, capacity)
{
}

template<class T> T PKCMailbox<T>::Receive()
{
    m_available.Wait();
    PKCProtectionInstance lock(&m_lock);
    if (!(m_pQueue->GetCount() > 0)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h" << "(" << 63L << ") : " << "the queue is out of step with the mailbox handler" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pQueue->Pop();
}

template<class T> long PKCMailbox<T>::Send(const T* item)
{
    PKCProtectionInstance lock(&m_lock);
    if (m_pQueue->IsFull())
        return 1;
    m_available.Release();
    m_pQueue->Push(item);
    return 0;
}
#endif
#endif
#ifndef FABLE_LIBPK_PKCMAILBOX_H
#define FABLE_LIBPK_PKCMAILBOX_H
#ifdef FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23
#include "libpk/PKCCriticalSection.h"
#include "libpk/PKCSemaphore.h"
// Layout:00c4bc20 constructs the real critical section at+0,stores queue+18,
// constructs semaphore+1c; GetCount00c4be10 locks this then queries queue+18.
// Descriptive libpk naming retained from existing GetCount binding; no PDB.
class PKCMailbox {
public:
#if defined(FABLE_RETAIL_CSEGMENTFILE_PASS23) || defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23)
 // Native C4BC20: queue pointer then semaphore capacity.
 PKCMailbox(void* queue,long capacity);
#endif
 PKCCriticalSection m_criticalSection;
 void* m_pQueue;
 PKCSemaphore m_semaphore;
 long GetCount();
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_RETURN_CONTEXT_PASS23
 // Existing descriptive canonical name; nativeC4BC80 returns dequeued unsigned request id.
 unsigned long GetResult();
#endif
};
#endif
#endif
