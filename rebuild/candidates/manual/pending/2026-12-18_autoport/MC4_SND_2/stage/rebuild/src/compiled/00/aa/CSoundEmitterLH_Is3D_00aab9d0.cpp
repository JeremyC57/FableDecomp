// CSoundEmitterLH::Is3D() const -- return the positional (3-D) flag
// Leaf: ?Is3D@CSoundEmitterLH@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAB9D0, 4 bytes. Vtable 0x0129E6EC (CSoundEmitterLH) slot 18; name from engine/CASoundEmitter.h.
#define FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS
#include "engine/CSoundEmitterLH.h"

bool CSoundEmitterLH::Is3D() const
{
    return Positional;
}
