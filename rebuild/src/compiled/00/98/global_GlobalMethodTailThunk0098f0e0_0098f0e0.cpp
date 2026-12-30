// CThreadedFile::SetObjectPriority(unsigned long uid, EThreadedFilePriority priority) -- give a queued read of this file another priority
// Leaf: ?SetObjectPriority@CThreadedFile@@QAEXKW4EThreadedFilePriority@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098F0E0, 10 bytes: `mov ecx, offset 0x013BC870 ; jmp 0x0098EFF0`; the arguments stay where the caller put them.
// Identity: Ego_r.pdb + FableWin.pdb ?SetObjectPriority@CThreadedFile@@QAEXKW4EThreadedFilePriority@@@Z; it forwards to the CThreadedFileManager member of
//   the same name (0x0098EFF0), and its caller 0x009D5630 passes the bank's ThreadedFile as `this`.
// Global: CThreadedFile::Manager 0x013BC870 (both PDBs: `dynamic initializer for 'CThreadedFile::Manager''; private static, spelling of the landed 0x0098F090).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_BANK_WAIT_PASS33                         // the private static CThreadedFile::Manager
#define FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY          // CThreadedFile::SetObjectPriority
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_SETOBJECTPRIORITY   // CThreadedFileManager::SetObjectPriority
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#include "engine/CThreadedFileManager.h"
void CThreadedFile::SetObjectPriority(unsigned long uid, EThreadedFilePriority priority)
{
    Manager.SetObjectPriority(uid, priority);
}
