// CStreamRequestWorker::CStreamRequestWorker(PKCStreamRequestHandler*) -- the request queue: its critical section is the base (0x00C1C810), then the vector of requests, the semaphore (0, 30000)
//   (0x00C29FC0) and the worker thread, which is built here (class table 0x012B4024) and started (0x00C2A270).
// Leaf: ??0CStreamRequestWorker@@QAE@PAUPKCStreamRequestHandler@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??0CPredicateChain_00c27070@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27070, oracle length 187 bytes. Built under /EHsc.
// Table (kit C_PKTABLES_1): 0x012B4024 has two slots, the deleting destructor and ProcessNextRequest; the row had a local class with one slot that is not
//   there. The thread classes come from libpk/PKCThread.h now. Descriptive names: libpk has no PDB and no RTTI.
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_DINKUMWARE_VECTOR_DTOR_DECL
#include "libpk/DinkumwareVector.h"
#define FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
#include "libpk/PKCThread.h"

struct CStreamRequestWorker : PKCCriticalSection {
    std::vector<PKCStreamRequest*> m_requests;                     // +0x18
    PKCSemaphore m_semaphore;                                // +0x28
    PKCStreamWorkerThread* m_pThread;                              // +0x2C
    CStreamRequestWorker(PKCStreamRequestHandler* handler);
};

CStreamRequestWorker::CStreamRequestWorker(PKCStreamRequestHandler* handler)
    : PKCCriticalSection(), m_requests(), m_semaphore(0, 30000), m_pThread(0)
{
    m_pThread = new PKCStreamWorkerThread(handler, &m_semaphore, this, &m_requests);
    m_pThread->StartThread();
}
