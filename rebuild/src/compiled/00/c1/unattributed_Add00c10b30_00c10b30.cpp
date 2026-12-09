// CSoundEventManager::SetHeadroomBits(unsigned int) -- EH-framed: under the module lock (0x0143BB14) the audio resources at +0x7BC
//   receive the headroom bits out of line (@ 0x00C1BED0)
// Leaf: ?SetHeadroomBits@CSoundEventManager@@UAEXI@Z
// Flags: /EHsc
// Name (R-NFB20-1, run nfb20 2026-12-09; was the made-up ?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z): 0x00C10B30 is slot 0 of the libpk
//   engine vtable 0x012B2748, the LHA::CEngine slot that Ego_r TPI 0x62cc0 and FableWin TPI 0x70bec both declare as
//   `void SetHeadroomBits(unsigned int)` at vftable offset 0 (as slots 2 / 9 / 14: 0x00C10A90 / 0x00C10D40 / 0x00C12E50). Retail chain:
//   CSoundManagerLH::SetHeadroomBits 0x00A3E330 calls LHA::CSystem slot 6 GetEngine (CSoundSystem 0x00C0A590, the +0x38 manager) and
//   jumps through slot 0 with the bits. The class is the libpk light descriptive owner (no PDB or RTTI).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10B30, oracle length 100 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[bits] ; mov ecx,[esi+7BCh] ; push eax ; mov dword ptr [esp+18h],0 ; call 0x00C1BED0 ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// Callee 0x00C1BED0 keeps its landed spelling ?Add@CTarget_00c10b30@@QAEXPAX@Z (outside this run; its `this` is the +0x7BC
//   CAudioResources, libpk/CAudioResources.h does not declare it), reached through a view of the resources pointer.
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14

struct CTarget_00c10b30 {                          // landed spelling of the callee's class (0x00C1BED0)
    void Add(void* value);                         // 0x00C1BED0
};

void CSoundEventManager::SetHeadroomBits(unsigned int bits)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    reinterpret_cast<CTarget_00c10b30*>(Resources)->Add(reinterpret_cast<void*>(bits));
}
