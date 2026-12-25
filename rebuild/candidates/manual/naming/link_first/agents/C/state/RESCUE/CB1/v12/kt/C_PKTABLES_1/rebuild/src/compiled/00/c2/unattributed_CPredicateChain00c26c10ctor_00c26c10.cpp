// CRequestWorker::CRequestWorker(PKCRequestHandler*) -- the request queue: its critical section is the base (0x00C1C810), then the vector of requests, the semaphore (0, 30000)
//   (0x00C29FC0) and the worker thread, which is built here (class table 0x012B4010) and started (0x00C2A270).
// Leaf: ??0CRequestWorker@@QAE@PAUPKCRequestHandler@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??0CPredicateChain_00c26c10@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26C10, oracle length 187 bytes. Built under /EHsc.
// Table (kit C_PKTABLES_1): 0x012B4010 has two slots, the deleting destructor and ProcessNextRequest; the row had a local class with one slot that is not
//   there. The thread classes come from libpk/PKCThread.h now. Descriptive names: libpk has no PDB and no RTTI.
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_DINKUMWARE_VECTOR_DTOR_DECL
#include "libpk/DinkumwareVector.h"
#define FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
#include "libpk/PKCThread.h"

struct CRequestWorker : PKCCriticalSection {
    std::vector<PKCRequest*> m_requests;                     // +0x18
    PKCSemaphore m_semaphore;                                // +0x28
    PKCWorkerThread* m_pThread;                              // +0x2C
    CRequestWorker(PKCRequestHandler* handler);
};

CRequestWorker::CRequestWorker(PKCRequestHandler* handler)
    : PKCCriticalSection(), m_requests(), m_semaphore(0, 30000), m_pThread(0)
{
    m_pThread = new PKCWorkerThread(handler, &m_semaphore, this, &m_requests);
    m_pThread->StartThread();
}
