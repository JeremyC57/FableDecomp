// CSoundSystem::TimerUpdate() -- EH-framed: under the module's lock the music player is updated; when the system is driven by the timer and the next update is due, CSoundSystem::Update runs and the time of the next one is set, 1000 / rate ms from now
// Leaf: ?TimerUpdate@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C092D0, 175 bytes. Its one caller is CAudioResources::Tick 0x00C1C110, which passes the owner of the event manager.
// Name: descriptive (libpk has no PDB or RTTI). The class is the one of the landed Process 0x00C09270, which runs the same Update 0x00C091F0 when +0x74 is zero.
//   Was ?Close@CPixelShader_00c092d0@@QAEXXZ.
// Callees: CSoundPlayer::Update 0x00C15C70, GetTickCount (IAT 0x0143FDFC), CSoundSystem::Update 0x00C091F0, __ftol2.
// Shape: the save of edi is sunk into the armed path; the pool constant is -1000.0f.
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();   // IAT 0x0143FDFC

void CSoundSystem::TimerUpdate()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Player)
        Player->Update();
    if (!TimerDriven)
        return;
    unsigned long now = GetTickCount();
    if (now > NextUpdate) {
        Update();
        NextUpdate = now - (long)(-1000.0f / UpdateRate);
    }
}
