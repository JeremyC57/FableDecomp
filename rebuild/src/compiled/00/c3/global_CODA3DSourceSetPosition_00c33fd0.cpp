// Leaf: _CODA_3DSourceSetPosition@8
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#include "engine/CCoda3DSource.h"

#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_3DSourceSetPosition(CHANDLE source, const CVECTOR* position)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(source)->Get3D();
    CCodaVector coords(*position);
    spatial->SetPosition(coords);
}
