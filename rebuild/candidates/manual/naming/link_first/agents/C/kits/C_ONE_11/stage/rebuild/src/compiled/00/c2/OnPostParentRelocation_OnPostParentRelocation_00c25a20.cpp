// Leaf: ??0PKCTimerManager@@QAE@MJPAUPKCTimerTarget@@@Z
// PKCTimerManager::PKCTimerManager(float rate, long arg, PKCTimerTarget* target) -- keeps the target, the rate and the argument; the shutdown flag starts false
// Descriptive name (libpk/PKCTimerManager.h; the class name comes from the trace string ".\PKCTimerManager.cpp"). The constructor of CTimerHost 0x00C25B10 calls it.
#include "libpk/PKCTimerManager.h"

PKCTimerManager::PKCTimerManager(float rate, long arg, PKCTimerTarget* target)
    : m_pTarget(target)
{
    m_bShutdown = false;
    m_rate = rate;
    m_10 = arg;
}
