#ifndef FABLE_LIBPK_PKRACMASTEROBJECT_H
#define FABLE_LIBPK_PKRACMASTEROBJECT_H
// The master object of an asynchronous read, .\PKRACMasterObject.cpp (that text stands in Fable.exe, in the messages of every function below). It counts the
// objects sent and received and calls back when all have come. Descriptive member names: libpk has no PDB or RTTI; the class is named after its file.
#include "libpk/PKCProtectionInstance.h"
class PKRACMasterObjectCallback {
public:
    virtual void OnComplete(bool success, void* context);                    // slot 0
};
class PKRACMasterObject {
public:
    ~PKRACMasterObject();                                                    // 0x00C4C370
    void Complete();                                                         // 0x00C4C440
    bool Finalise();                                                         // 0x00C4CD80
private:
    unsigned long              NoSent;                                       // +0x00
    unsigned long              NoReceived;                                   // +0x04
    long                       NoFailures;                                   // +0x08
    PKRACMasterObjectCallback* PCallback;                                    // +0x0C
    PKCCriticalSection         Section;                                      // +0x10
    bool                       Finalised;                                    // +0x28
    void*                      PContext;                                     // +0x2C
};
#endif // FABLE_LIBPK_PKRACMASTEROBJECT_H
