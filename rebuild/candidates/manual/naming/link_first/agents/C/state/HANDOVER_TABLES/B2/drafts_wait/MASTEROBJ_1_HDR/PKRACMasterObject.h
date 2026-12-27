#ifndef FABLE_LIBPK_PKRACMASTEROBJECT_H
#define FABLE_LIBPK_PKRACMASTEROBJECT_H
// The master object of a read that is split into several, .\PKRACMasterObject.cpp (that text stands in the messages of the functions below; the class is
// named after it, as in libpk/PKRASlaveObject.h). It counts the reads sent and come back and answers its user when all have come. Descriptive member names:
// libpk has no PDB or RTTI. No class table: neither the constructor nor the destructor stores one.
#include "rebuild_abi.h"
#include "libpk/IUserCallback.h"
#include "libpk/PKCProtectionInstance.h"
struct CAsyncFileReader;
class PKRACMasterObject {
public:
    static PKRACMasterObject* FABLE_FASTCALL Create(IUserCallback* callback, unsigned long context);   // 0x00C4CC90
    PKRACMasterObject(IUserCallback* callback, unsigned long context);       // 0x00C4C2F0
    ~PKRACMasterObject();                                                    // 0x00C4C370
    void AddFailure();                                                       // 0x00C4C330
    void AddSent();                                                          // 0x00C4C6C0
    void ReceiveObject(bool success);                                        // 0x00C4C7A0
    void Complete();                                                         // 0x00C4C440
    bool Finalise();                                                         // 0x00C4CD80
    void ReadPart(CAsyncFileReader* reader, unsigned long block, unsigned long blocks, unsigned long offset, unsigned char* dest, unsigned long size);   // 0x00C4C8B0: through a buffer of the slave
    void ReadBlocks(CAsyncFileReader* reader, unsigned long block, unsigned long blocks, unsigned char* dest);   // 0x00C4CAB0: straight to dest
private:
    unsigned long      NoSent;                                               // +0x00
    unsigned long      NoReceived;                                           // +0x04
    unsigned long      NoFailures;                                           // +0x08
    IUserCallback*     PCallback;                                            // +0x0C
    PKCCriticalSection Section;                                              // +0x10
    bool               Finalised;                                            // +0x28
    unsigned long      Context;                                              // +0x2C, handed back to the callback
};
FABLE_STATIC_ASSERT(sizeof(PKRACMasterObject) == 0x30);                      // 0x00C4CC90 allocates that
#endif // FABLE_LIBPK_PKRACMASTEROBJECT_H
