// Leaf: _CODA_SourceSetPitch@8
// CODA_SourceSetPitch(CHANDLE hSource, float fPitch) -- C API of the sound library: sets the pitch of a source
// Name (one source: GameCODA SDK 2.10, CODA/include/CODA.h). Callee: CCodaSource::SetPitch 0x00C42FE0.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_SETPITCH_ONE
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
#include "engine/CCodaSource.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceSetPitch(CHANDLE hSource, float fPitch)
{
    static_cast<CCodaSource*>(hSource)->SetPitch(fPitch);
}
