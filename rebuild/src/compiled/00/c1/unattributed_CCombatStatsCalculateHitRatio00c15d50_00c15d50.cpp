// Leaf: ?GetEngineStatus@CSoundPlayer@@UAE?AW4EStatus@CMusicSystem@LHA@@AAM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15D50. one-source:LHA::CMusicSystem::GetEngineStatus, FableWin TPI 70ade and Ego_r 62bb2, slot 6. Slot 6 at 012b2a74 matches the LHA::CMusicSystem declaration. GetCurrentInfo 00c2d420 leads to stopped, priming and playing values 0, 1 and 2, matching the PDB enum. Playing reports the position fraction. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive.
#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;  // 0x0143BB14: the module's critical section

LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float& position)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    long current;
    long loopCount;
    long length;
    // Fable.exe tests al here (0x00C15D98) although 0x00C2D420 answers in eax (0x00C2D47D: mov eax,1). With bool, char or unsigned char as the answer, 0x00C2D420 gets
    // mov al,1; without the cast, or with (bool), this place gets test eax,eax. The answer is 1 or 0, so the cast loses nothing.
    if (!(unsigned char)Instances->GetCurrentInfo(&current, &loopCount, &length))
        return E_STATUS_STOPPED;
    if (current < 0 || length < 0)
        return E_STATUS_PRIMING;
    position = (float)current / length;
    return E_STATUS_PLAYING;
}
