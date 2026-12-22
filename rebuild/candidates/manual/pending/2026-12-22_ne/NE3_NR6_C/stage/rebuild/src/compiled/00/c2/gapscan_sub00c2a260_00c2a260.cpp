// PKCThread::ProcessNextRequest() -- the base thread has no work: returns 0
// Leaf: ?ProcessNextRequest@PKCThread@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A260, 3 bytes.
// Name: descriptive (libpk has no PDB or RTTI): slot 1 of the PKCThread class table 0x012B4148; the tables of the two derived threads, 0x012B4010 and
//   0x012B4024, hold the landed PKCWorkerThread::ProcessNextRequest 0x00C26B20 and PKCStreamWorkerThread::ProcessNextRequest 0x00C26F80 there.
#include "libpk/PKCThread.h"

long PKCThread::ProcessNextRequest()
{
    return 0;
}
