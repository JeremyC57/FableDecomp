// PKCWorkerThread::~PKCWorkerThread() -- compiler-generated: jump to ~PKCThread
// Leaf: ??1PKCWorkerThread@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26AA0.
// Name: descriptive: ProcessNextRequest 0x00C26B20 is landed as a member of PKCWorkerThread, the thread object that 0x00C26C10 builds with the class table 0x012B4010.

#include "libpk/PKCThread.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(PKCWorkerThread* object) { object->PKCWorkerThread::~PKCWorkerThread(); }
}
