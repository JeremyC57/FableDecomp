// Leaf: ?SetBuffers@CFileInstaller@@QAEXPAXJ@Z
// CFileInstaller::SetBuffers(void* buffers, long count) -- under the installer's critical section (+4), hand the buffer block to InitBuffers (0x009C5310)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C5650, length 64 bytes.
// Callees: CCriticalSectionLock::CCriticalSectionLock @ 0x00A62920 (the section, 0) and its destructor @ 0x00A629A0 (an 8-byte local), InitBuffers @ 0x009C5310
// (on `this`, both arguments forwarded). Shape: the two arguments re-read from the stack after the lock constructor, `ret 8`.
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/Win32Types.h"
#include "engine/CCriticalSectionLock.h"

class CFileInstaller { public:
    unsigned char          _pad[4];
    _RTL_CRITICAL_SECTION m_section;              // +0x04
    void SetBuffers(void* buffers, long count);
protected:
    void InitBuffers(unsigned long buffers, unsigned long count);   // 0x009C5310 (NF374: Ego_r + FableWin ?InitBuffers@CFileInstaller@@IAEXKK@Z)
};

void CFileInstaller::SetBuffers(void* buffers, long count)
{
    CCriticalSectionLock lock(m_section, false);
    InitBuffers((unsigned long)buffers, (unsigned long)count);
}