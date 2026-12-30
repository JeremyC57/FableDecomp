// CSoundPlayer::StopAll() -- under the library's lock, stops both streams of the instance manager at +8, when there is one
// Leaf: ?StopAll@CSoundPlayer@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15AA0, 93 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+0x8] ; test ecx,ecx ; mov dword ptr [esp+14h],0 ; pop esi ; je skip ; call CInstanceManager::StopAll ; skip: lea ecx,[esp] ; mov dword ptr [esp+10h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+8] ; mov fs:[0],ecx ; add esp,14h ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI), that of the function it hands on to, CInstanceManager::StopAll 0x00C2D2D0. The only caller is
//   CSoundSystem::StopMusic 0x00C08A80.
// Shape: esi is popped before the branch, `this` is not needed any more.
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundPlayer::StopAll()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Instances)
        Instances->StopAll();
}
