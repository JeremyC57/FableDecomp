// CBankFileAsync::RestartAbortedReads() -- under the bank lock, re-queue every read in ReadsToRestart with the threaded file and empty the set
// Leaf: ?RestartAbortedReads@CBankFileAsync@@AAEXXZ
// NF28 (2026-11-12, queue land1011ef): was landed as CBankFileAsync::RestartReads. Ego_r.pdb 0x00B29C60 and FableWin.pdb 0x02FF6F90 both list
//   ?RestartAbortedReads@CBankFileAsync@@AAEXXZ (private, void) next to HandleFailedAllocation (0x009D5BF0, which fills ReadsToRestart);
//   neither PDB has a ?RestartReads@ symbol.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5A90, 200 bytes (+ int3 padding). __fastcall, no arguments, `ret`.
// Label correction: catalogued as "CMusicManager::UpdateRegistrations" (a forge auto-name). The lock is taken on the
//   critical section at +0x14c and the set walked is at +0x134: the retail CBankFileAsync layout of the landed ctor
//   0x009D5F80 (CriticalSection +0x14c, ReadsToRestart +0x134), and each element's +0x28 is CBankFileAsyncData::BankFile.
// Callees: CCriticalSectionLock ctor 0x00A62920 / dtor 0x00A629A0; CThreadedFile::AddObject(const CThreadedFileObjectDesc&)
//   0x0098F350 (forwards to g_ThreadedFileManager.AddObject, returns the new object UID); the STLport
//   _Rb_tree::_M_erase(root) of the pointer set 0x009D7430 (frees the nodes with free 0x00BFEA14).
// Shape: a range-for over an STLport set<CBankFileAsyncData*>: the iterator's ++ (_M_increment) is inline -- right child then
//   leftmost, else climb while we are our parent's right child; the end test reloads the header. Each restarted read gets a
//   fresh UID from the bank's threaded file for its stored load descriptor. The set's clear() is inline too: _M_erase(root)
//   only when the count is non-zero, then the header is re-linked to itself (leftmost, root 0, rightmost) and the count zeroed.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // 0x004292C0
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY    // 0x009D7430
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILEASYNC_UPDATEPENDING_BODY        // the private RestartAbortedReads
#define FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER            // CBankFileAsync is a friend of CBankFileAsyncData
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_ADDOBJECT_DECL          // 0x0098F350
#include "fable_string.h"
#include "engine/EThreadedFilePriority.h"
#include "engine/CThreadedFileObjectDesc.h"
#include "fable_threaded_file.h"
#include "engine/CBankFileAsync.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CCriticalSectionLock.h"

void CBankFileAsync::RestartAbortedReads()
{
    CCriticalSectionLock lock(CriticalSection, false);
    for (std::set<CBankFileAsyncData*>::iterator it = ReadsToRestart.begin(); it != ReadsToRestart.end(); ++it) {
        CBankFileAsyncData* data = *it;
        data->ThreadedFileUID = data->BankFile.ThreadedFile->AddObject(data->LoadDesc);
    }
    ReadsToRestart.clear();
}
