// CSoundEmitterLH::IsActive() const -- return the active flag
// Leaf: ?IsActive@CSoundEmitterLH@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAB9F0, 4 bytes. Vtable 0x0129E6EC (CSoundEmitterLH) slot 20; name from engine/CASoundEmitter.h.
#define FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS
#include "engine/CSoundEmitterLH.h"

bool CSoundEmitterLH::IsActive() const
{
    return Active;
}
