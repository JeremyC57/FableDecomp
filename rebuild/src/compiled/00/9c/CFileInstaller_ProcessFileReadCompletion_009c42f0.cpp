// Leaf: ?ProcessFileReadCompletion@CFileInstaller@@IAEXXZ
// CFileInstaller::ProcessFileReadCompletion() -- under the installer's critical section (+4): when a completed read is queued at +0x74, post it (0x009C4120) and clear the slot
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C42F0, length 64 bytes.
// Callees: CCriticalSectionLock::CCriticalSectionLock @ 0x00A62920 (the section, false) and its destructor @ 0x00A629A0 (an 8-byte local), the protected
// CFileInstaller::PostFileReadCompletion(CActiveRead*) @ 0x009C4120 (on `this`, the record). Shape: the record pointer is re-read from memory for the
// push after the null test: the header's `CActiveRead* volatile PCompletedRead` (Ego_r / FableWin cv modifier; the completion thread writes it).
// wfr3 C16 (u30): ported onto engine/CFileInstaller.h (Ego_r / FableWin layout: CriticalSection +0x04, PCompletedRead +0x74; the protected
//   ?PostFileReadCompletion@CFileInstaller@@IAEXPAVCActiveRead@1@@Z, the self of 0x009C4120) and engine/CCriticalSectionLock.h
//   (FABLE_RETAIL_CCRITICALSECTIONLOCK: ??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z / ??1CCriticalSectionLock@@QAE@XZ).
//   Was a row-local CFileInstaller with ProcessReadCompletionData(void*) and a CCriticalSectionLock_Retail stand-in.
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/CCriticalSectionLock.h"
#include "engine/CFileInstaller.h"

void CFileInstaller::ProcessFileReadCompletion()
{
    CCriticalSectionLock lock(CriticalSection, false);
    if (PCompletedRead) {
        PostFileReadCompletion(PCompletedRead);
        PCompletedRead = 0;
    }
}
