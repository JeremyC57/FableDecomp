#ifndef FABLE_LIBPK_PKCTHREAD_H
#define FABLE_LIBPK_PKCTHREAD_H
// PKCThread -- libpk's thread object (descriptive; libpk has no PDB or RTTI, the name is the landed Join 0x00C2A2A0's). Base class of the
// worker threads with the class tables 0x012B4010 and 0x012B4024.
#ifdef FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
// Opt-in (kit C_PKTABLES_1, off by default): the members and the constructors of the thread object and of its two worker threads, for the rows that build
// them. Class tables: 0x012B4148 (0x00C2A2E0, 0x00C2A260), 0x012B4010 (0x00C26A80, 0x00C26B20), 0x012B4024 (0x00C26EE0, 0x00C26F80).
#include "libpk/CSemaphore.h"
#include "libpk/PKCSemaphore.h"
class PKCCriticalSection;
struct PKCRequest;
struct PKCStreamRequest;
struct PKCRequestHandler;
struct PKCStreamRequestHandler;
class PKCThread {
public:
    PKCThread(unsigned long stackSize);            // 0x00C2A230
    virtual ~PKCThread();                          // slot 0; 0x00C2A2D0
    virtual long ProcessNextRequest();             // slot 1; 0x00C2A260
    void StartThread();                            // 0x00C2A270: CreateThread with the stack size, the handle to +0x0C
#ifdef FABLE_RETAIL_PKCTHREAD_JOIN
    void Join();                                   // 0x00C2A2A0: waits for the thread and closes its handle
#endif
    CSemaphore m_finished;                         // +0x04
    unsigned long m_stackSize;                     // +0x08
    void* m_hThread;                               // +0x0C
};
class PKCWorkerThread : public PKCThread {
public:
    PKCWorkerThread(PKCRequestHandler* handler, PKCSemaphore* semaphore, PKCCriticalSection* section, std::vector<PKCRequest*>* requests)
        : PKCThread(0x3000), m_pHandler(handler), m_pSemaphore(semaphore), m_pSection(section), m_pRequests(requests) { }
    virtual ~PKCWorkerThread();   // 0x00C26AA0: compiler-generated; Fable.exe calls it out of line from the deleting destructor
    virtual long ProcessNextRequest();             // slot 1; 0x00C26B20
    PKCRequestHandler*         m_pHandler;         // +0x10
    PKCSemaphore*              m_pSemaphore;       // +0x14 the queue's semaphore
    PKCCriticalSection*        m_pSection;         // +0x18 the queue's critical section (its base)
    std::vector<PKCRequest*>*  m_pRequests;        // +0x1C the queue's requests
};
class PKCStreamWorkerThread : public PKCThread {
public:
    PKCStreamWorkerThread(PKCStreamRequestHandler* handler, PKCSemaphore* semaphore, PKCCriticalSection* section, std::vector<PKCStreamRequest*>* requests)
        : PKCThread(0x3000), m_pHandler(handler), m_pSemaphore(semaphore), m_pSection(section), m_pRequests(requests) { }
    virtual ~PKCStreamWorkerThread();   // 0x00C26F00: compiler-generated; Fable.exe calls it out of line from the deleting destructor
    virtual long ProcessNextRequest();             // slot 1; 0x00C26F80
    PKCStreamRequestHandler*         m_pHandler;   // +0x10
    PKCSemaphore*                    m_pSemaphore; // +0x14
    PKCCriticalSection*              m_pSection;   // +0x18
    std::vector<PKCStreamRequest*>*  m_pRequests;  // +0x1C
};
#else
struct CClass_00c36140 {                             // the member's class is not known
    ~CClass_00c36140();                            // 0x00C36140
    unsigned char m_body[0xc];
};
class PKCThread {
public:
    virtual ~PKCThread();                          // slot 0; 0x00C2A2D0
    virtual long ProcessNextRequest();             // slot 1; 0x00C2A260 (returns 0; the two worker threads override it)
    CClass_00c36140 m_member;                      // +0x04
};
// The two worker threads (descriptive: their ProcessNextRequest rows are landed under these names). Their destructors are compiler-generated.
class PKCWorkerThread : public PKCThread {         // class table 0x012B4010
public:
    virtual long ProcessNextRequest();             // slot 1; 0x00C26B20
};
class PKCStreamWorkerThread : public PKCThread {   // class table 0x012B4024
public:
    virtual long ProcessNextRequest();             // slot 1; 0x00C26F80
};
#endif
#endif
