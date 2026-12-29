// CSoundPlayer::Update() -- EH-framed: under the module's lock, the update of the player's instance manager (+0x08)
// Leaf: ?Update@CSoundPlayer@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15C70, 90 bytes. Its one caller is CSoundSystem::TimerUpdate 0x00C092D0, which passes the player at +0x60.
// Name: descriptive (libpk has no PDB or RTTI). The landed members of the class (Stop 0x00C15CD0 and its neighbours) use the same instance manager at +0x08.
//   Was ?Update@CTCInventoryMagic_00c15c70@@QAEXXZ.
// Callees: CInstanceManager::Update 0x00C2D490.
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
struct CInstanceManager { void Update(); };       // 0x00C2D490

void CSoundPlayer::Update()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Instances->Update();
}
