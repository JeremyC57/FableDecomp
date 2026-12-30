#ifndef FABLE_LIBPK_PKCTIMERMANAGER_H
#define FABLE_LIBPK_PKCTIMERMANAGER_H
// libpk's PKCTimerManager, which calls its target so many times a second, and the object that gives it a thread; the class name comes from the trace string
// ".\PKCTimerManager.cpp" (0x00C25B10 line 10). Descriptive names (libpk has no PDB and no RTTI). Declarations only.
#include "libpk/PKCThreadManager.h"
struct PKCTimerTarget {
    virtual void Tick();                                 // slot 0
};
struct PKCTimerManager {                                 // 0x14 bytes, class table 0x012B3FA0
    PKCTimerManager(float rate, long arg, PKCTimerTarget* target);   // 0x00C25A20
    virtual void ThreadMain();                           // slot 0: 0x00C259E0
    void InitiateShutdown();                             // 0x00C25A50
    bool m_bShutdown;                                    // +0x04
    PKCTimerTarget* m_pTarget;                           // +0x08
    float m_rate;                                        // +0x0C ticks per second
    long m_10;                                           // +0x10
};
class CTimerHost {                                       // 0x18 bytes, no class table of its own
public:
    CTimerHost(float rate, long arg, PKCTimerTarget* target, const PKCThreadParams* params);   // 0x00C25B10
    ~CTimerHost();                                       // 0x00C25C20
    PKCTimerManager m_timer;                             // +0x00
    PKCThreadManager* m_pThread;                         // +0x14
};
#endif
