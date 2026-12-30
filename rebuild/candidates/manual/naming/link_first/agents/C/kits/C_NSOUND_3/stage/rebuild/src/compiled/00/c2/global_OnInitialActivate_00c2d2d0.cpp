// CInstanceManager::StopAll() -- fades every instance out at once, then lets the idle ones run to their end.
// Leaf: ?StopAll@CInstanceManager@@QAEXXZ
// Name: descriptive (libpk has no PDB or RTTI). The only caller is CSoundPlayer::StopAll 0x00C15AA0.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D2D0: FadeOutAll 0x00C2D210 with 0, then a tail jump to StartIdleInstances 0x00C2D160.
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/CInstanceManager.h"

void CInstanceManager::StopAll()
{
    FadeOutAll(0.0f);
    StartIdleInstances();
}
