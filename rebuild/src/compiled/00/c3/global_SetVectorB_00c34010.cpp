// CODA_3DSourceSetVelocity(CHANDLE hSource, const CVECTOR* vector) -- Copy the supplied vector and dispatch to the accepting object.
// Leaf: _CODA_3DSourceSetVelocity@8
// Naming (kit C_ONE_12C, 2026-12-31): the self was ?SetVectorB@@YGXPAUCameraConstants@Row00c41c40@@PBUVec@2@@Z.
// Identity: own wrapper00c34010 calls setter00c41380; field0x164 and mask0x10000. GameCODA SDK 2.10 C API, CODA.h; the setter is CCoda3DSource::SetVelocity.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#define FABLE_RETAIL_CCODA3DSOURCE_DISTANCECALLBACK
#include "engine/CCoda3DSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_3DSourceSetVelocity(CHANDLE hSource, const CVECTOR* pcvVelocity)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(hSource)->Get3D();
    CCodaVector coords(*pcvVelocity);
    spatial->SetVelocity(coords);
}
