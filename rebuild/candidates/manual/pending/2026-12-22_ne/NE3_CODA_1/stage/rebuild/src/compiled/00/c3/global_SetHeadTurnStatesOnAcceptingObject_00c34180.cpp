// CODA_3DSourceSetConeAngles(CHANDLE source, unsigned int inner, unsigned int outer) -- set both cone angles of a 3D source
// Leaf: _CODA_3DSourceSetConeAngles@12
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34180, __stdcall.
// Name (descriptive, one source: GameCODA SDK 2.10): the CODAApi.lib Api3DSource.obj export whose call goes to CCoda3DSource::SetConeInner 0x00C41530 and SetConeOuter 0x00C41550.
//   Retail's fork makes the Is3D test once where the SDK build makes it twice; the rest of the body is the same. Neighbour of the landed
//   CODA_3DSourceSetPosition 0x00C33FD0.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETTERS
#include "engine/CCoda3DSource.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_3DSourceSetConeAngles(CHANDLE source, unsigned int inner, unsigned int outer)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(source)->Get3D();
    spatial->SetConeInner(inner);
    spatial->SetConeOuter(outer);
}
