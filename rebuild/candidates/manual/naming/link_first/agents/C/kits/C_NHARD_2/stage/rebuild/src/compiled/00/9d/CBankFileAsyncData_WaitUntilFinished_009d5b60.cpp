// CBankFileAsyncData::WaitUntilFinished() -- block until this asynchronous read has completed: unless async reads are off or the read already finished, set up the buffer, kick the bank's pending requests, drop the bank lock and wait on the threaded file for this read
// Leaf: ?WaitUntilFinished@CBankFileAsyncData@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5B60, 130 bytes (+14 int3), __fastcall, no arguments, returns bool.
// Callees: CCriticalSectionLock::CCriticalSectionLock(CRITICAL_SECTION*, bool) 0x00A62920, ~CCriticalSectionLock
// 0x00A629A0, CCriticalSectionLock::Release 0x00A62960, CBankFileAsyncData::SetupBuffer(bool) 0x009D52D0, the
// bank's RestartAbortedReads 0x009D5A90, CThreadedFile::WaitForObjectToFinish 0x0098F370.
// Layout: as the landed CBankFileAsyncData::GetData 0x009D5580 (the bank at +0x28 with its critical section
// at +0x14C); Ego_r.pdb names ThreadedFileUID +0x18, Finished +0x44; the bank's ThreadedFile object at
// +0x110 and DisableAsync at +0x149 (the retail CBankFileAsync offsets).
// Shape: the stack lock (8 bytes, `sub esp,8`) is taken first; the early-success tests share the final
// `~lock ; return true` tail, the SetupBuffer failure has its own `~lock ; return false` exit; the lock is
// released explicitly before the blocking wait and destroyed again (a no-op) on the way out.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_BANK_WAIT_PASS33                         // CThreadedFile::WaitForObjectToFinish 0x0098F370, the private SetupBuffer 0x009D52D0
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILEASYNC_UPDATEPENDING_BODY        // the private RestartAbortedReads 0x009D5A90
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "fable_string.h"
#include "engine/EThreadedFilePriority.h"
#include "fable_threaded_file.h"
#include "engine/CBankFileAsync.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CCriticalSectionLock.h"

bool CBankFileAsyncData::WaitUntilFinished()
{
    CCriticalSectionLock lock(BankFile.CriticalSection, false);
    if (!BankFile.DisableAsync && !Finished) {
        if (!SetupBuffer(true))
            return false;
        AllowRestart = false;
        BankFile.RestartAbortedReads();
        lock.Release();
        BankFile.ThreadedFile->WaitForObjectToFinish(ThreadedFileUID);
    }
    return true;
}
