// CODA_3DSourceSetMaxDistance(CHANDLE source, float maxDistance) -- set the maximum distance of a 3D source
// Leaf: _CODA_3DSourceSetMaxDistance@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34050, __stdcall.
// Name (descriptive, one source: GameCODA SDK 2.10): the CODAApi.lib Api3DSource.obj export whose call goes to CCoda3DSource::SetMaxDistance 0x00C41440.
//   Retail's fork makes the Is3D test once where the SDK build makes it twice; the rest of the body is the same. Neighbour of the landed
//   CODA_3DSourceSetPosition 0x00C33FD0.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETTERS
#include "engine/CCoda3DSource.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_3DSourceSetMaxDistance(CHANDLE source, float maxDistance)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(source)->Get3D();
    spatial->SetMaxDistance(maxDistance);
}
