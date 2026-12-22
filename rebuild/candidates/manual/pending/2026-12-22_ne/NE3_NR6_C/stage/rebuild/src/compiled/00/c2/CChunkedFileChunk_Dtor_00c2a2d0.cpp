// PKCThread::~PKCThread() -- store the class table, then destroy the member at +0x04
// Leaf: ??1PKCThread@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A2D0.
// Name: descriptive: base of the two worker threads (their destructors 0x00C26AA0 and 0x00C26F00 jump here); landed units call this class PKCThread. Slot 0 of its table is 0x00C2A2E0.

#include "libpk/PKCThread.h"

#pragma auto_inline(off)   // the deleting destructor 0x00C2A2E0 calls the destructor, as retail does
PKCThread::~PKCThread()
{
}
#pragma auto_inline(on)
