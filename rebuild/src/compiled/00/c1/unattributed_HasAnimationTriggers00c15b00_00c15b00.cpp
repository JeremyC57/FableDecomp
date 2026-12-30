// CSoundPlayer::IsFinished() -- under the library's lock, whether both streams of the instance manager at +8 have finished; true when there is no manager
// Leaf: ?IsFinished@CSoundPlayer@@QAE_NXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15B00, 133 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+8] ; test ecx,ecx ; mov dword ptr [esp+14h],0 ; pop esi ; jne query ; lea ecx,[esp] ; mov dword ptr [esp+10h],-1 ; call ~PKCProtectionInstance ; mov al,1 ; mov ecx,[esp+8] ; mov fs:[0],ecx ; add esp,14h ; ret ; query: push ebx ; call CInstanceManager::StartIdleInstances ; lea ecx,[esp+4] ; mov bl,al ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; mov al,bl ; pop ebx ; mov fs:[0],ecx ; add esp,14h ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller CSoundSystem::WaitForMusic 0x00C08AE0 waits until it answers true.
// Shape: esi is popped before the branch and ebx pushed only on the path that asks; the answer stays in bl across the lock's destructor.
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

bool CSoundPlayer::IsFinished()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CInstanceManager* instances = Instances;
    if (!instances)
        return true;
    return instances->StartIdleInstances();
}
