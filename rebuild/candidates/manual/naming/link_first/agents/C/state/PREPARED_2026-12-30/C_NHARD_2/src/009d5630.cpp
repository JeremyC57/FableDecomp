// CBankFileAsyncData::ChangeLoadingPriority(EThreadedFilePriority priority) -- pass a new priority for this read to the bank's threaded file
// Leaf: ?ChangeLoadingPriority@CBankFileAsyncData@@QAEXW4EThreadedFilePriority@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5630.
// Identity: Ego_r.pdb + FableWin.pdb ?ChangeLoadingPriority@CBankFileAsyncData@@QAEXW4EThreadedFilePriority@@@Z, as the landed callers 0x00BE0420 and 0x00BE06B0
//   bind it. Was the free __fastcall stand-in CBankFileAsyncData_ChangeLoadingPriority.
// Callee: CThreadedFile::SetObjectPriority 0x0098F0E0 (both PDBs; was a local Consumer::SetPriority).
// Layout: engine/CBankFileAsyncData.h (ThreadedFileUID +0x18, BankFile +0x28); engine/CBankFileAsync.h (ThreadedFile +0x110, a counted pointer).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILEASYNCDATA_CHANGELOADINGPRIORITY
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#include "fable_string.h"
#include "fable_threaded_file.h"
#include "engine/CBankFileAsync.h"
#include "engine/CBankFileAsyncData.h"
void CBankFileAsyncData::ChangeLoadingPriority(EThreadedFilePriority priority)
{
    if (ThreadedFileUID)
        BankFile.ThreadedFile->SetObjectPriority(ThreadedFileUID, priority);
}
