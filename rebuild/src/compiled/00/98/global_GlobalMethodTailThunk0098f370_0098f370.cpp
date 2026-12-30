// CThreadedFile::WaitForObjectToFinish(unsigned long uid) -- block until a queued read has finished
// Leaf: ?WaitForObjectToFinish@CThreadedFile@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098F370, 10 bytes: `mov ecx, offset 0x013BC870 ; jmp 0x0098F1E0`; the arguments stay where the caller put them.
// Identity: Ego_r.pdb + FableWin.pdb ?WaitForObjectToFinish@CThreadedFile@@QAEXK@Z; it forwards to the CThreadedFileManager member of the same name,
//   and its caller passes the bank's ThreadedFile as `this`. Was the stand-in GlobalMethodTailThunk_0098f370 over an AutoTinyThunkTarget.
// Global: CThreadedFile::Manager 0x013BC870 (both PDBs: `dynamic initializer for 'CThreadedFile::Manager''; private static, spelling of the landed 0x0098F090).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_BANK_WAIT_PASS33                         // WaitForObjectToFinish of both classes and the private static CThreadedFile::Manager
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#include "engine/CThreadedFileManager.h"
void CThreadedFile::WaitForObjectToFinish(unsigned long uid)
{
    Manager.WaitForObjectToFinish(uid);
}
