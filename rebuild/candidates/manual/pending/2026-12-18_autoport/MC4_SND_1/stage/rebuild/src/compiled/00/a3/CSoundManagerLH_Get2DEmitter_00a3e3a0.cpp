// CSoundManagerLH::Get2DEmitter() -- return the manager's own 2-D sound emitter (+0x44)
// Leaf: ?Get2DEmitter@CSoundManagerLH@@UAEAAVCASoundEmitter@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E3A0, 4 bytes. Vtable 0x0129D2C4 slot 9 (descriptive name, engine/CASoundManager.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

CASoundEmitter& CSoundManagerLH::Get2DEmitter()
{
    return *Emitter2D;
}
