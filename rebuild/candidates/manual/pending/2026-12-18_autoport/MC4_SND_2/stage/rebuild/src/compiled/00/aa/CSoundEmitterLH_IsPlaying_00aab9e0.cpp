// CSoundEmitterLH::IsPlaying() const -- return the playing flag
// Leaf: ?IsPlaying@CSoundEmitterLH@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAB9E0, 4 bytes. Vtable 0x0129E6EC (CSoundEmitterLH) slot 19; name from engine/CASoundEmitter.h.
#define FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS
#include "engine/CSoundEmitterLH.h"

bool CSoundEmitterLH::IsPlaying() const
{
    return Playing;
}
