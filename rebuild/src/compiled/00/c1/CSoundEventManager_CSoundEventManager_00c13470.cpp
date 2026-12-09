// CSoundEventManager::~CSoundEventManager() -- EH-framed destructor (vtable 0x012B2748; state 1 at entry): the module's profiling lock (0x0143BB14; @ 0x00C0FFC0 / 0x00C0FFE0, state 2) is held around Shutdown (@ 0x00C123B0), then the four owned parts at +0x7c4 / +0x7bc / +0x7b8 / +0x7b4 are deleted through non-virtual destructors (@ 0x00C25C20, @ 0x00C1C230, and two whose implicit destructors only destroy their PKCWorkerQueue member at +0xc @ 0x00C14630 / 0x00C14560) and cleared, and the members at +0x7d8 (@ 0x00C25E90, state 0) and the event set at +0x2c (@ 0x00C22520) destroyed
// Leaf: ??1CSoundEventManager@@QAE@XZ
// Not virtual (R-NFB17-1, run sndsys 2026-12-09; was ??1CSoundEventManager@@UAE@XZ): vtable 0x012B2748 (37 slots) has no
//   deleting-destructor slot; the only callers are ~CSoundSystem 0x00C09380's direct call before operator delete (0x00C09418) and the
//   unreferenced ??_GCSoundEventManager@@QAEPAXI@Z 0x00C09810 that delete emits. The class stays polymorphic (the vptr store at entry)
//   through its slot 0 (0x00C10B30), SetHeadroomBits since R-NFB20-1 (run nfb20; was AddToWorld). Body and funclet block unchanged.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C1C230 ??1CTripleResource_00c1c230@@QAE@XZ (was ??1CPartB_00c13470@@QAE@XZ)
// Binder port (run ares, R-NFB20-2 (b), 2026-12-09): the +0x7BC part is the shared libpk/CAudioResources.h class (opt-in
//   FABLE_RETAIL_CAUDIORESOURCES_DTOR): 0x00C1C230 is ??1CAudioResources@@QAE@XZ (was the local CTripleResource_00c1c230), and the
//   `delete` emits the pick-any ??_GCAudioResources@@QAEPAXI@Z COMDAT that retail keeps at 0x00C135B0.
// Flags: /EHsc
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   chunk 431/435's CPanel/CPanelItem names came from propagated UI labels (renamed from 00/c1/C3DMesh2_C3DMesh200c13470dtor_00c13470.cpp).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13470, oracle length 268 bytes. Built under /EHsc.
// Retail bytes:  ... mov [esp+0Ch],esi ; mov dword ptr [esi],12B2748h ; mov ebx,1 ; push offset g_section ; lea ecx,[esp+14h] ; mov [esp+24h],ebx ; call CProfileLock::CProfileLock ; mov ecx,esi ; mov byte ptr [esp+20h],2 ; call Shutdown ; lea ecx,[esp+10h] ; mov byte ptr [esp+20h],bl ; call ~CProfileLock ; mov edi,[esi+7C4h] ; xor ebx,ebx ; cmp edi,ebx ; je a ; mov ecx,edi ; call ~CPartA ; push edi ; call operator delete ; add esp,4 ; mov [esi+7C4h],ebx ; a: ... (+7BCh with ~CPartB) ... mov edi,[esi+7B8h] ; cmp edi,ebx ; je c ; lea ecx,[edi+0Ch] ; call ~CPartC::member ; push edi ; call operator delete ; add esp,4 ; mov [esi+7B8h],ebx ; c: ... (+7B4h) ... lea ecx,[esi+7D8h] ; mov byte ptr [esp+20h],bl ; call ~CMember7D8 ; lea ecx,[esi+2Ch] ; mov dword ptr [esp+20h],-1 ; call ~CMember2C ; ... ret
// Header port (run sndown, R-NFB20-2 (b) / R-NFB21-1, 2026-12-09; was a local model): the class is the shared libpk/CSoundEventManager.h
//   owned-parts branch (FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS, the layout 0x00C11D00 builds): the +0x2C set is libpk/CSoundEventSet.h's
//   aggregate (QAE dtor 0x00C22520, R-NFB21-1), the +0x7D8 fader is libpk/CFader.h's (dtor 0x00C25E90 = ??1CFader@@QAE@XZ, was the stand-in
//   ??1CMember7D8_00c13470@@QAE@XZ), and the helpers take 0x00C11D00's class names (CVtable_012b4030 +0x7B4, CVtable_012b401c +0x7B8; was
//   CPartD / CPartC_00c13470).
// Binder port (run timer, 2026-12-09): the +0x7C4 timer host is the header's forward-declared CTimerHost, completed here; its destructor
//   0x00C25C20 is ??1CTimerHost@@QAE@XZ (was the stand-in ??1CPartA_00c13470@@QAE@XZ) and the delete emits ??_GCTimerHost@@QAEPAXI@Z
//   (retail's pick-any copy 0x00C13590).
// Identity: renamed (sweep1, 2026-10-25) from C3DMesh2_00c13470::~C3DMesh2 (manifest C3DMesh2::~C3DMesh2 propagated): the
//   vptr store is the CSoundEventManager vtable 0x012B2748 and the lock-guarded call is its Shutdown 0x00C123B0 (agent433:
//   'destructor 0x00C13470 landed as "C3DMesh2", a propagated label'); the worker queues are the landed PKCWorkerQueue
//   destructors 0x00C14630 / 0x00C14560. The other parts keep their address names.
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#define FABLE_RETAIL_CAUDIORESOURCES_DTOR
#include "libpk/CSoundEventManager.h"
void __cdecl operator delete(void* block);
extern PKCCriticalSection g_lock_0143bb14;  // 0x0143BB14: the module's critical section

class CTimerHost { public: unsigned char _body[0x18]; ~CTimerHost(); };   // +0x7C4 (ctor 0x00C25B10, dtor 0x00C25C20)
struct PKCWorkerQueue_00c14630 { unsigned char _body[4]; ~PKCWorkerQueue_00c14630(); };   // 0x00C14630
struct PKCWorkerQueue_00c14560 { unsigned char _body[4]; ~PKCWorkerQueue_00c14560(); };   // 0x00C14560
struct CVtable_012b4030 {                  // +0x7B4 helper (ctor 0x00C26E90, 0x40 bytes): implicit destructor, only the +0xc member
    unsigned char _pad[0xc];
    PKCWorkerQueue_00c14560 m_queue;
    unsigned char _pad2[0x40 - 0x10];
};
struct CVtable_012b401c {                  // +0x7B8 helper (ctor 0x00C26A30, 0x40 bytes)
    unsigned char _pad[0xc];
    PKCWorkerQueue_00c14630 m_queue;
    unsigned char _pad2[0x40 - 0x10];
};

CSoundEventManager::~CSoundEventManager()
{
    {
        PKCProtectionInstance lock(&g_lock_0143bb14);
        Shutdown();
    }
    if (Timer) {                           // each clear sits inside its own test (retail places the store before the join)
        delete Timer;
        Timer = 0;
    }
    if (Resources) {
        delete Resources;
        Resources = 0;
    }
    if (HelperB) {
        delete HelperB;
        HelperB = 0;
    }
    if (HelperA) {
        delete HelperA;
        HelperA = 0;
    }
}
