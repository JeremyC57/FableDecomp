#ifndef FABLE_LIBPK_CSEMAPHORE_H
#define FABLE_LIBPK_CSEMAPHORE_H
// CSemaphore -- libpk's holder of one Win32 semaphore (descriptive; libpk has no PDB or RTTI). The thread object keeps one at +4.
// The destructor 0x00C36140 (CloseHandle) is landed under a stand-in class name that libpk/PKCThread.h uses, so it is not declared here.
struct CSemaphore {
    void* m_handle;                                              // +0x00
    CSemaphore(long initialCount, long maximumCount);            // 0x00C36120
    long Wait(unsigned long timeout);                            // 0x00C36150; 1 when the wait timed out
    void Release();                                              // 0x00C36170
};
#endif
