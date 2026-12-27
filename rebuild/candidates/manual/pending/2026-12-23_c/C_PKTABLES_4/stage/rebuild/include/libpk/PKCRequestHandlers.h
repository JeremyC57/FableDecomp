#ifndef FABLE_LIBPK_PKCREQUESTHANDLERS_H
#define FABLE_LIBPK_PKCREQUESTHANDLERS_H
// The two request handlers of libpk's sound event manager, and the interfaces through which the worker threads (PKCThread.h) call them. Class tables,
// one slot each: 0x012B4018 CStreamLoadHandler, slot 0 Process 0x00C267E0; 0x012B402C CStreamCompletionHandler, slot 0 Process 0x00C26DE0.
// Descriptive names (libpk has no PDB and no RTTI): the landed ones of the two Process rows and of the two threads. The request that a thread hands on is
// the pooled resource (PKCRequest there) or the stream buffer (PKCStreamRequest there).
struct CSoundEventManager;
struct CStreamBuffer;
class CPooledResource;
#ifdef _MSC_VER
#define FABLE_LIBPK_INTERFACE __declspec(novtable)   // Fable.exe has no class table of the two interfaces
#else
#define FABLE_LIBPK_INTERFACE
#endif
struct FABLE_LIBPK_INTERFACE PKCRequestHandler {
    virtual void Process(CPooledResource* request) = 0;
};
struct FABLE_LIBPK_INTERFACE PKCStreamRequestHandler {
    virtual void Process(CStreamBuffer* request) = 0;
};
struct CStreamLoadHandler : PKCRequestHandler {                // 8 bytes
    CStreamLoadHandler(CSoundEventManager* owner) : Owner(owner) { }
    virtual void Process(CPooledResource* request);            // 0x00C267E0
    CSoundEventManager* Owner;                                 // +0x04
};
struct CStreamCompletionHandler : PKCStreamRequestHandler {    // 8 bytes
    CStreamCompletionHandler(CSoundEventManager* owner) : Owner(owner) { }
    virtual void Process(CStreamBuffer* request);              // 0x00C26DE0
    CSoundEventManager* Owner;                                 // +0x04
};
#endif
