// PKCStreamWorkerThread::~PKCStreamWorkerThread() -- compiler-generated: jump to ~PKCThread
// Leaf: ??1PKCStreamWorkerThread@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26F00.
// Name: descriptive: ProcessNextRequest 0x00C26F80 is landed as a member of PKCStreamWorkerThread, the thread object that 0x00C27070 builds with the class table 0x012B4024.

#include "libpk/PKCThread.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(PKCStreamWorkerThread* object) { object->PKCStreamWorkerThread::~PKCStreamWorkerThread(); }
}
