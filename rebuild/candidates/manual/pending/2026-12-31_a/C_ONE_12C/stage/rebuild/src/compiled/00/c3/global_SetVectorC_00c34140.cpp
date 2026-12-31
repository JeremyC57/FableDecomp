// CODA_3DSourceSetConeDirection(CHANDLE hSource, const CVECTOR* vector) -- Copy the supplied vector and dispatch to the accepting object.
// Leaf: _CODA_3DSourceSetConeDirection@8
// Naming (kit C_ONE_12C, 2026-12-31): the self was ?SetVectorC@@YGXPAUCameraConstants@Row00c41c40@@PBUVec@2@@Z.
// Identity: own wrapper00c34140 calls setter00c413e0; field0x170 and mask0x80000. GameCODA SDK 2.10 C API, CODA.h; the setter is CCoda3DSource::SetConeDirection.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#define FABLE_RETAIL_CCODA3DSOURCE_DISTANCECALLBACK
#include "engine/CCoda3DSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_3DSourceSetConeDirection(CHANDLE hSource, const CVECTOR* pcvDirection)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(hSource)->Get3D();
    CCodaVector coords(*pcvDirection);
    spatial->SetConeDirection(coords);
}
