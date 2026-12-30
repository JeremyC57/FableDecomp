// CSoundSystem::WaitForMusic() -- asks the music player at +0x60 under the library's lock until it has finished, and sleeps 100 ms after every question
// Leaf: ?WaitForMusic@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08AE0, 133 bytes (`ret`), EH frame (the lock).
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The only caller, ~CSoundSystem 0x00C09380, comes here right after StopMusic 0x00C08A80.
//   The object at +0x60 is the music player of table 0x012B2A74.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over the lock 0x0143BB14, CSoundPlayer::IsFinished 0x00C15B00, Sleep (IAT 0x0143FE1C, held in edi).
// Shape: the lock lives in an inner scope (state 0 while it is alive, -1 before Sleep); the done flag is bl.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);   // IAT 0x0143FE1C

#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundSystem::WaitForMusic()
{
    bool done;
    do {
        done = true;
        {
            PKCProtectionInstance lock(&g_soundSystemLock);
            if (Player && !Player->IsFinished())
                done = false;
        }
        Sleep(100);
    } while (!done);
}
