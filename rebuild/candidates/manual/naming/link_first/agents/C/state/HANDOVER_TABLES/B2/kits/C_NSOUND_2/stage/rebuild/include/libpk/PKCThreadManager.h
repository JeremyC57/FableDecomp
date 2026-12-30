#ifndef FABLE_LIBPK_PKCTHREADMANAGER_H
#define FABLE_LIBPK_PKCTHREADMANAGER_H
// libpk's PKCThreadManager, one thread that runs its target; the class name comes from its trace string ".\PKCThreadManager.cpp" (0x00C35510 line 6,
// 0x00C355E0 line 23). Descriptive names (libpk has no PDB and no RTTI). Declarations only.
#include "libpk/PKCSemaphore.h"
struct PKCThreadParams {                                 // 8 bytes, read by the constructor for CreateThread and SetThreadPriority
    unsigned long m_stackSize;                           // +0x00
    long m_priority;                                     // +0x04, 0 leaves the thread as it was created
};
struct PKCThreadTarget { virtual void Run(); };           // what a thread runs, slot 0 of its class table: 0x00C47F10 for the decoder, 0x00C259E0 for the timer
class PKCThreadManager {                                 // 0x0C bytes, no class table
public:
    PKCThreadManager(void* target, const PKCThreadParams* params);   // 0x00C355E0; params may be null
    ~PKCThreadManager();                                 // 0x00C354A0
    PKCThreadTarget* m_pTarget;                          // +0x00
    void* m_hThread;                                     // +0x04
    PKCSemaphore m_done;                                 // +0x08, released by the thread procedure 0x00C35510 at its end
};
unsigned long __stdcall PKCThreadProc(void* parameter);  // 0x00C35510, the parameter is a PKCThreadManager
#endif
