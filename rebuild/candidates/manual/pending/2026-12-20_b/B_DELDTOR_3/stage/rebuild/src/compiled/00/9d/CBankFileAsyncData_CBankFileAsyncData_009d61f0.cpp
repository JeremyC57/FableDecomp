// CBankFileAsyncData::~CBankFileAsyncData() -- unless aborted: under the bank's critical section, drop this request from the bank's instance and restart sets, spin (unlocking around Sleep(0)) until any outstanding threaded read has finished, and give the pool handle back; then return an internally allocated buffer to the global allocator (destroying the allocator when it empties and is flagged to die) and run the base destructors
// Leaf: ??1CBankFileAsyncData@@UAE@XZ
// Flags: /d2inlT114
// Inline-budget: /d2inlT114 (EXTRA_RULES 2026-11-08 preference 2; replaces the nf140 FABLE_FORCEINLINE in the header) -- retail
//   expands the header inlines CMemoryAllocator::Deallocate and Destroy (engine/CMemoryAllocator.h opt-in
//   FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE, plain inline) here; at the default threshold both stay calls (DIFFER 319v348).
//   Sweep NF145: T74..T113 all DIFFER, T114 is the smallest match (T114..T2000 match on 0x00BD9B90; /d2inlS85 also matches there).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D61F0, length 348 bytes (+ int3 padding), ebp frame aligned to 8, plain ret.
// NF28 (2026-11-12, queue land1011dz): callees respelled HasReadFinished -> CThreadedFile::RemoveObject, Free_00a62ed0 ->
//          CMovableResourceMemoryPool::FreeResource (shared header).
// Callees: CCriticalSectionLock ctor @ 0x00A62920 / Unlock @ 0x00A62960 / Lock @ 0x00A62980 / dtor @ 0x00A629A0,
//          set<CBankFileAsyncData*>::erase(const key&) @ 0x009D7F40 (_Rb_tree, twice), CThreadedFile::RemoveObject(ulong)
//          @ 0x0098EC90 (a thunk onto the global thread manager that ignores `this`), Sleep (kernel32 import 0x0143FE1C,
//          hoisted into edi), CMovableResourceMemoryPool::FreeResource @ 0x00A62ED0, CMemoryAllocator::EnterSynchronisation @ 0x009F2000 /
//          CMemoryAllocator::LeaveSynchronisation @ 0x009F2010, CMemoryAllocator::InternalDeallocate @ 0x009F2920 / GetAllocationCount
//          @ 0x009F1F10 / ~CMemoryAllocator @ 0x009F2310 / operator delete @ 0x009F1F90 (the landed
//          GFFreeFromGlobalAllocator body, inlined), CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300. Vtables 0x0129B8B4 (primary) /
//          0x0129B8A0 (the threaded-file request base inside CBankFileAsyncData) / 0x0129B860 (that base's own).
// Globals: the loading allocator @ 0x013CAA90 and its destroy-when-empty flag @ 0x013CAA94.
// Layout: Ego_r.pdb CBankFileAsyncData (0x48; two vptrs): Data +8, Buffer +0xc, Length +0x10, SkipBytes +0x14,
//          ThreadedFileUID +0x18, MemoryPool +0x1c, MemoryHandle +0x20, InternalAllocatedBufferSize +0x24, BankFile +0x28,
//          Finished +0x44, BufferLocked +0x45, AllowRestart +0x46, Aborted +0x47; the bank's sets at +0x128 / +0x134, its
//          critical section at +0x14c, its threaded file (counted pointer) at +0x110.
// Shape: the erase key is the implicit `this` temporary (one frame word reused by both erases); the lock local is
//          8-aligned (`and esp,-8`); the wait is a peeled test plus a do-while that unlocks around Sleep(0), the threaded
//          file reached through an inline accessor so the object loads before the UID push (a direct member chain pushes
//          first); the buffer free is the inlined GFFreeFromGlobalAllocator with the buffer read into edi before the lock.
// Model (2026-12-22, kit B_DELDTOR_3): the shared CBankFileAsyncData, CBankFileAsync and CCriticalSectionLock (were local models). The first base is CThreadedFileCallback, table 0x0129B8B4 with three slots; its destructor is compiler-generated (Ego_r.pdb, FableWin.pdb, Ego_d.pdb), so no table of that base is stored here.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR   // retail stores no table of the base here (0x009D633D stores only 0x0129B860)
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY   // erase(const key&) 0x009D7F40 declared only: no copies of it or of the range erase 0x009D7760 here
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "fable_compiler.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CMemoryAllocator.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);   // import 0x0143FE1C
class CThreadedFile {                              // no shared header: the one member this row calls
public:
    bool RemoveObject(unsigned long uid);          // 0x0098EC90 ?RemoveObject@CThreadedFile@@QAE_NK@Z (Ego_r.pdb / FableWin.pdb)
};

CBankFileAsyncData::~CBankFileAsyncData()
{
    if (!Aborted) {
        CCriticalSectionLock lock(BankFile.CriticalSection, false);
        BankFile.AsyncDataInstances.erase(this);
        BankFile.ReadsToRestart.erase(this);
        if (ThreadedFileUID) {
            if (!BankFile.ThreadedFile->RemoveObject(ThreadedFileUID)) {
                do {
                    lock.Release();
                    Sleep(0);
                    lock.Lock();
                } while (!BankFile.ThreadedFile->RemoveObject(ThreadedFileUID));
            }
        }
        if (MemoryPool && MemoryHandle != -1) {
            MemoryPool->FreeResource(MemoryHandle);
            MemoryHandle = -1;
            Buffer = 0;
            Data = 0;
        }
    }
    if (InternalAllocatedBufferSize > 0)
        CMemoryAllocator::Deallocate(Buffer);
}
