// CSoundManagerLH::GetReceiver() -- return the manager's sound receiver (+0x48)
// Leaf: ?GetReceiver@CSoundManagerLH@@UAEAAVCASoundReceiver@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E3B0, 4 bytes. Vtable 0x0129D2C4 slot 11 (engine/CASoundManager.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

CASoundReceiver& CSoundManagerLH::GetReceiver()
{
    return *Receiver;
}
