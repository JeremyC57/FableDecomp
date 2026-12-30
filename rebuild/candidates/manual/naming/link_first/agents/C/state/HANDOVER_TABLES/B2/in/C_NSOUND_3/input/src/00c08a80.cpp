// CSoundSystem::StopMusic() -- under the library's lock, tells the music player at +0x60, when there is one, to stop at once.
// Leaf: ?StopMusic@CSoundSystem@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08A80, 93 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+0x60] ; test ecx,ecx ; mov dword ptr [esp+14h],0 ; pop esi ; je skip ; call CSoundPlayer::StopAll ; skip: lea ecx,[esp] ; mov dword ptr [esp+10h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+8] ; mov fs:[0],ecx ; add esp,14h ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The object at +0x60 is what GetMusicSystem answers; its function 0x00C15AA0 fades both
//   streams out in no time and lets the idle ones run to their end. The only caller, ~CSoundSystem 0x00C09380, calls this first and then waits for the end in
//   0x00C08AE0.
// Shape: esi is popped before the branch, `this` is not needed any more.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundSystem::StopMusic()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Player)
        Player->StopAll();
}
