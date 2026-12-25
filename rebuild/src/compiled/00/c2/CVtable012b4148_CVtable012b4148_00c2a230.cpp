// PKCThread::PKCThread(unsigned long stackSize) -- the thread object: its semaphore (0, 1) (0x00C36120) and the stack size that StartThread 0x00C2A270 uses.
// Leaf: ??0PKCThread@@QAE@K@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??0CVtable_012b4148@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A230, oracle length 34 bytes.
// Table (kit C_PKTABLES_1): 0x012B4148 has two slots, 0x00C2A2E0 and 0x00C2A260; the row had a local class with one. The class comes from libpk/PKCThread.h now.
#define FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS
#include "libpk/DinkumwareVector.h"
#include "libpk/PKCThread.h"

PKCThread::PKCThread(unsigned long stackSize)
    : m_finished(0, 1)
    , m_stackSize(stackSize)
{
}
