// PKCDefaultFileManager::PKCDefaultFileManager(unsigned long unitSize) -- EH-framed constructor mirroring the landed destructor 0x00C1A230 (vtable 0x012B30E4; the manifest's "FileManager_CreateHandler"): the +4 critical section (@ 0x00C1C810; state 1), the node allocator at +0x1c (vtable 0x012B30EC) handed to the +0x20 PKCTRRedblackMap (@ 0x00C1AE20), the request queue at +0x44 (root @ 0x00C1B340 with capacity 0x28, its address homed on the frame for the root unwind @ 0x00C1AEA0 (state 2), the node @ 0x00C1AFD0 over the root; state 3), the PKCSemaphore at +0x78 (@ 0x00C29FC0 with (0, 1); state 4), +0x80 cleared and the unit size at +0x84; the body creates the worker thread (`CreateThread`, 0x3000-byte stack, procedure 0x00C1AC30 over `this`) into +0x7c, raising the "Could not create thread" warning (PKCDefaultFileManager.cpp line 234, assert hook at 0x0143BB2C, CDebugBreak on the string's slot; state 5) when it fails, and sleeps 20 ms
// Leaf: ??0PKCDefaultFileManager@@QAE@K@Z
// The queue, the mailbox, the semaphore and the critical section come from libpk/PKCMailbox.h.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1AC40, oracle length 337 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,8 ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; lea ecx,[esi+4] ; mov dword ptr [esp+18h],0 ; mov dword ptr [esi],12B30E4h ; call PKCCriticalSection::PKCCriticalSection ; lea eax,[esi+1Ch] ; push eax ; lea ecx,[esi+20h] ; mov byte ptr [esp+1Ch],1 ; mov dword ptr [eax],12B30ECh ; call PKCTRRedblackMap::PKCTRRedblackMap ; lea edi,[esi+44h] ; push 28h ; mov ecx,edi ; mov [esp+10h],edi ; call PKCStaticQueue::PKCStaticQueue ; push 28h ; push edi ; lea ecx,[edi+14h] ; mov byte ptr [esp+20h],2 ; call PKCMailbox::PKCMailbox ; push 1 ; push 0 ; lea ecx,[esi+78h] ; mov byte ptr [esp+20h],3 ; call PKCSemaphore::PKCSemaphore ; mov eax,[esp+20h] ; push 0 ; push 0 ; push esi ; push offset ThreadProc ; push 3000h ; push 0 ; mov byte ptr [esp+30h],4 ; mov dword ptr [esi+80h],0 ; mov [esi+84h],eax ; call [__imp_CreateThread] ; test eax,eax ; mov [esi+7Ch],eax ; jne ok ; mov ecx,[_afxPchNil] ; mov [esp+20h],ecx ; mov edx,offset ".\PKCDefaultFileManager.cpp" ; lea ecx,[esp+20h] ; mov byte ptr [esp+18h],5 ; call operator<< ; ... mov edx,0EAh ; ... call operator<<Number ; ... call operator<< ("Could not create thread") ; ... call operator<< ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+20h] ; call eax ; skip: lea ecx,[esp+20h] ; mov byte ptr [esp+18h],4 ; call ~CString ; lea ecx,[esp+20h] ; call CDebugBreak::CDebugBreak ; ok: push 14h ; call [__imp_Sleep] ; ... mov eax,esi ; ... ret 4
// Naming (sweep1, 2026-10-25): one model for the constructor 0x00C1AC40 and the destructor 0x00C1A230, which the
//   landed rows wrote over different layouts (the constructor's +4 handle table / +0x1c sink / +0x20 dispatcher and
//   the destructor's 0x40-byte "handle table" at +4 are one layout): +0x04 a critical section (0x00C1C810 / 0x00C1C820
//   wrap the InitializeCriticalSection / DeleteCriticalSection imports), +0x1c the map's node allocator (vtable
//   0x012B30EC: slot 0 0x00C1B320 operator delete, slot 1 0x00C1B330 operator new(0x18) = one map node), +0x20 the
//   PKCTRRedblackMap (0x00C1AE20 builds its sentinel, root +0x1c, last-found +0x20; FINDINGS chunk 433), +0x44 the
//   request queue (CRequestQueue: PKCStaticQueue 0x00C1B340 / 0x00C1AEA0 and the PKCMailbox at +0x58 the destructor sends to), +0x78
//   the landed PKCSemaphore (0x00C29FC0 / Wait 0x00C2A090; 0x00C29FB0 closes its handle). The class names come from
//   the strings ".\PKCDefaultFileManager.cpp" (the warnings) and "PKCStaticQueue.h"; the base (vtable 0x012B2FB8, pure
//   slots) is named descriptively PKCFileManager; no PDB covers libpk.
// Label correction: the landed row was CFileManager_00c1ac40 over address-named members; the catalog's
//   "FileManager_CreateHandler" is descriptive.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stackSize, unsigned long (__stdcall* procedure)(void*), void* parameter, unsigned long flags, unsigned long* threadId);

struct SFileRequest {                           // seven words: handle, key and five qualifiers
    void* m_hFile;
    void* m_pKey;
    long m_a;
    long m_b;
    long m_c;
    long m_d;
    long m_e;
};

#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#include "libpk/PKCMailbox.h"                  // with PKCStaticQueue, PKCSemaphore and PKCCriticalSection

class CRequestQueue {                           // 0x34 bytes: the static queue and its mailbox
public:
    PKCStaticQueue<SFileRequest> m_queue;           // +0x00
    PKCMailbox<SFileRequest> m_mailbox;         // +0x14
    CRequestQueue(long capacity);               // 0x00C1B6D0
    ~CRequestQueue();                           // 0x00C1B2A0
};

class CMapNodeAllocator {                       // vtable 0x012B30EC: the map's heap node allocator
public:
    virtual void Free(void* node);              // slot 0 (0x00C1B320: operator delete)
    virtual void* Allocate();                   // slot 1 (0x00C1B330: operator new(0x18))
};

struct PKCTRRedblackMapNode {                      // 0x18 bytes
    PKCTRRedblackMapNode* Left;                    // +0x00
    PKCTRRedblackMapNode* Right;                   // +0x04
    PKCTRRedblackMapNode* Parent;                  // +0x08
    long               Colour;                  // +0x0c
    unsigned long      Key;                     // +0x10
    void*              Value;                   // +0x14
};

class PKCTRRedblackMap {                        // 0x24 bytes
public:
    CMapNodeAllocator* PAllocator;              // +0x00
    PKCTRRedblackMapNode  Sentinel;                // +0x04
    PKCTRRedblackMapNode* Root;                    // +0x1c
    PKCTRRedblackMapNode* LastFound;               // +0x20
    PKCTRRedblackMap(CMapNodeAllocator* allocator);   // 0x00C1AE20
};

// Table (kit C_PKTABLES_1, 2026-12-25): the interface 0x012B2FB8 and this class 0x012B30E4 have two slots, Open and the deleting destructor; the row had only
//   the destructor, in slot 0. The interface comes from the shared header now.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR
#include "libpk/PKCFileManager.h"

class PKCDefaultFileManager : public PKCFileManager {   // vtable 0x012B30E4
public:
    virtual CAudioFile* Open(const unsigned short* name);   // slot 0 (0x00C1ABB0)
    virtual ~PKCDefaultFileManager();           // slot 1 (deleting: 0x00C1B6B0)
    PKCCriticalSection m_lock;                  // +0x04
    CMapNodeAllocator  m_allocator;             // +0x1c
    PKCTRRedblackMap   m_files;                 // +0x20
    CRequestQueue      m_requests;              // +0x44 (its mailbox at +0x58)
    PKCSemaphore       m_done;                  // +0x78
    void*              m_hThread;               // +0x7c
    long               m_80;
    unsigned long      m_unitSize;                // +0x84
    static unsigned long __stdcall ThreadProc(void* manager);   // 0x00C1AC30
    PKCDefaultFileManager(unsigned long unitSize);
};

inline CRequestQueue::CRequestQueue(long capacity)  // out-of-line copy 0x00C1B6D0; inlined here
    : m_queue(capacity), m_mailbox(&m_queue, capacity)
{
}

PKCDefaultFileManager::PKCDefaultFileManager(unsigned long unitSize)
    : m_lock(), m_allocator(), m_files(&m_allocator), m_requests(0x28), m_done(0, 1), m_80(0), m_unitSize(unitSize)
{
    m_hThread = CreateThread(0, 0x3000, ThreadProc, this, 0, 0);
    if (!m_hThread) {
        {
            CString line;
            line << ".\\PKCDefaultFileManager.cpp" << "(" << (long)234 << ") : " << "Could not create thread" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Sleep(20);
}
