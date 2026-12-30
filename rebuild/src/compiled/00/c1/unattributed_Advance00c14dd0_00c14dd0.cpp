// PKCDeferredBank::Advance() -- one step of the atmosphere system under the library's lock: its atmospheres, its maps and its running instances, then the count of steps at +0x70
// Leaf: ?Advance@PKCDeferredBank@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14DD0, 112 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,esi ; mov dword ptr [esp+14h],0 ; call UpdateAtmospheres ; mov ecx,[esi+8] ; call CNavigatorSwitch::SendStateAndReset ; mov ecx,[esi+0Ch] ; call CInstanceRegistry::Update ; mov eax,[esi+70h] ; inc eax ; lea ecx,[esp+4] ; mov [esi+70h],eax ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI); libpk/CSoundAtmos.h declares the class. The only caller is CSoundSystem::Update 0x00C091F0.
// The object at +8 is a CResourceRegistry; its function 0x00C2A890 is landed as a member of CNavigatorSwitch, an older name of the same object.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
#define FABLE_RETAIL_CNAVIGATORSWITCH_SEND_ALL
#include "libpk/CResourceVisitors.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void PKCDeferredBank::Advance()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    UpdateAtmospheres();
    reinterpret_cast<CNavigatorSwitch*>(m_pResources)->SendStateAndReset();
    m_pInstances->Update();
    ++m_limits.m_first;
}
