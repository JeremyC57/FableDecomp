// CStreamRequestWorker::~CStreamRequestWorker() -- worker-queue destructor: under its own critical section it appends a null (quit) request to the request vector and releases the semaphore once, then joins the worker thread and deletes it; the compiler then destroys the semaphore, the vector and the critical section
// Leaf: ??1CStreamRequestWorker@@QAE@XZ
// DEF62 insn (2026-12-09, RN62-1 best-guess rule): element respelt to the landed descriptive libpk name PKCStreamRequest, the element
//   of this queue chain (_Insert_n 0x00C14080): its worker thread pops vector<PKCStreamRequest*> (PKCStreamWorkerThread::ProcessNextRequest 0x00C26F80, erase 0x00C27020; ctor 0x00C27070) and 0x00C26EC0 PostRequest pushes a PKCStreamRequest* through 0x00C27130.
//   The queue ctor hands this +0x18 vector to that thread at +0x1c. No PDB / RTTI / string names it (descriptive_names.tsv).
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C2A150 ?Release@PKCSemaphore@@QAEXXZ (was ?Release@PKCSemaphore_00c14560@@QAEXXZ)
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C14560, 204 bytes (+ int3 padding), __fastcall `ret`, EH-framed.
// Identity: a libpk worker queue (no vtable): the critical section +0 (InitializeCriticalSection @ 0x00C1C810 /
//   DeleteCriticalSection @ 0x00C1C820), a VC7.1 Dinkumware vector of request pointers +0x18 (16 bytes: allocator word,
//   _Myfirst +0x1c, _Mylast +0x20, _Myend +0x24; `_Insert_n` @ 0x00C14080), the semaphore +0x28 (Release @ 0x00C2A150
//   = ReleaseSemaphore(h, 1, 0) with a PKCSemaphore.cpp warning; destructor @ 0x00C29FB0 = CloseHandle) and the worker
//   thread +0x2c (polymorphic, deleted through its virtual deleting destructor; Join @ 0x00C2A2A0 waits on its handle,
//   sleeps 20 ms and closes it). The sound-event manager's destructor 0x00C13470 deletes the part that holds this
//   queue at +0xc (part pointer +0x7B4); the sibling queue type is @ 0x00C14630.
// Callees: the scoped lock @ 0x00C0FFC0 / 0x00C0FFE0 over the section, operator delete @ 0x00BFE9BC (the vector's
//   _Tidy, inline).
// Shape: EH states: 2 = all three members alive (`mov ebx,2`, `this` homed for the unwind funclets), 3 = the lock;
//   `insert(end(), 0)` reduces to the `_Insert_n(_Mylast, 1, &zero)` call (the unused offset/return folds away, the
//   zero temporary stored after the pushes); the destructor's members die semaphore, vector (inline _Tidy, the zero
//   register reused for the three stores), critical section. operator delete must be declared `throw()` (as VC7.1's
//   <new> does): a plain declaration adds an EH state-0 store before the vector's inline _Tidy and moves the zero
//   register ahead of the lock (the state 2 then stored as an immediate).
// Label correction: the catalog's `DetailCache_Cleanup` is propagated; descriptive names.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??1PKCWorkerQueue_00c14560@@QAE@XZ. It is the destructor of the worker whose constructor is 0x00C27070; the class comes from
//   libpk/CStreamQueues.h, with the critical section as its base (a local class with local copies of the section, the vector and the thread before).
#define FABLE_RETAIL_CSTREAMQUEUES_WORKER_MEMBERS
#define FABLE_RETAIL_DINKUMWARE_VECTOR_INSERT
#define FABLE_RETAIL_PKCTHREAD_JOIN
#include "libpk/CStreamQueues.h"

CStreamRequestWorker::~CStreamRequestWorker()
{
    {
        PKCProtectionInstance lock(this);
        m_requests.insert(m_requests.end(), 0);
        m_semaphore.Release();
    }
    m_pThread->Join();
    delete m_pThread;
}
