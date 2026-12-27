#ifndef FABLE_LIBPK_CSTREAMQUEUES_H
#define FABLE_LIBPK_CSTREAMQUEUES_H
// The two stream queues of the sound event manager (its +0x7B4 and +0x7B8) and the request workers that they own. A queue hands its handler (at +0x04) to
// its worker, and the worker's thread passes every request to that handler. Class tables, one slot each: 0x012B401C CStreamLoadQueue, slot 0 PostRequest
// 0x00C26A60; 0x012B4030 CStreamCompletionQueue, slot 0 PostRequest 0x00C26EC0. The workers have no table.
// Descriptive names (libpk has no PDB and no RTTI): the queues are named for the landed handlers they hold (libpk/PKCRequestHandlers.h).
#include "libpk/PKCRequestHandlers.h"
#ifdef FABLE_RETAIL_CSTREAMQUEUES_WORKER_MEMBERS           // the files that hold a member function of a worker
#include "libpk/PKCProtectionInstance.h"
#include "libpk/DinkumwareVector.h"
#ifndef FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
#define FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
#endif
#include "libpk/PKCThread.h"
struct CRequestWorker : PKCCriticalSection {               // 0x30 bytes; the section is the base
    std::vector<PKCRequest*> m_requests;                   // +0x18
    PKCSemaphore m_semaphore;                              // +0x28
    PKCWorkerThread* m_pThread;                            // +0x2C
    CRequestWorker(PKCRequestHandler* handler);            // 0x00C26C10
    ~CRequestWorker();                                     // 0x00C14630
    void Push(PKCRequest* request);                        // 0x00C26CD0
};
struct CStreamRequestWorker : PKCCriticalSection {         // 0x30 bytes; the section is the base
    std::vector<PKCStreamRequest*> m_requests;             // +0x18
    PKCSemaphore m_semaphore;                              // +0x28
    PKCStreamWorkerThread* m_pThread;                      // +0x2C
    CStreamRequestWorker(PKCStreamRequestHandler* handler); // 0x00C27070
    ~CStreamRequestWorker();                               // 0x00C14560
    void Push(PKCStreamRequest* request);                  // 0x00C27130
};
#else
struct PKCRequest;
struct PKCStreamRequest;
struct CRequestWorker {                                    // 0x30 bytes
    unsigned char m_body[0x30];
    CRequestWorker(PKCRequestHandler* handler);            // 0x00C26C10
    ~CRequestWorker();                                     // 0x00C14630
    void Push(PKCRequest* request);                        // 0x00C26CD0
};
struct CStreamRequestWorker {                              // 0x30 bytes
    unsigned char m_body[0x30];
    CStreamRequestWorker(PKCStreamRequestHandler* handler); // 0x00C27070
    ~CStreamRequestWorker();                               // 0x00C14560
    void Push(PKCStreamRequest* request);                  // 0x00C27130
};
#endif

struct CStreamLoadQueue {                                  // 0x40 bytes
    virtual void PostRequest(unsigned char flag, PKCRequest* request);          // slot 0; 0x00C26A60
    CStreamLoadHandler m_handler;                          // +0x04
    CRequestWorker m_worker;                               // +0x0C
    CSoundEventManager* m_pOwner;                          // +0x3C
    CStreamLoadQueue(CSoundEventManager* owner);           // 0x00C26A30; the compiler writes the destructor (0x00C14700)
};
struct CStreamCompletionQueue {                            // 0x40 bytes
    virtual void PostRequest(unsigned char flag, PKCStreamRequest* request);    // slot 0; 0x00C26EC0
    CStreamCompletionHandler m_handler;                    // +0x04
    CStreamRequestWorker m_worker;                         // +0x0C
    CSoundEventManager* m_pOwner;                          // +0x3C
    CStreamCompletionQueue(CSoundEventManager* owner);     // 0x00C26E90; the compiler writes the destructor (0x00C14710)
};
#endif
