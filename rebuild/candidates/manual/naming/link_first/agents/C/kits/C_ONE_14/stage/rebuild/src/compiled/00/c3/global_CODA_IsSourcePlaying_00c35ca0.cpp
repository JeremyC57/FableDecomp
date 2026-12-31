// CODA_IsSourcePlaying(source) -- the CODA C API wrapper: nonzero when the source's +0x10 state flags have any of 0x217
// Leaf: _CODA_SourceIsPlaying@4
// Name (chunk 586): LogStatus 0x00C27760 gates its "CODA reports source IS playing(" line on this call; a `__stdcall` CODA API
// wrapper (ret 4) like CODA_GetSourcePosition 0x00C35CC0 (& 0x216); 0x00C278BE tests the full eax, so it returns long.
// Body: CCodaSource::IsPlaying of the GameCODA SDK (engine/CCodaSource.h), expanded here.
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCodaSource.h"

extern "C" long __stdcall CODA_SourceIsPlaying(CHANDLE hSource)
{
    return static_cast<CCodaSource*>(hSource)->IsPlaying() ? 1 : 0;
}
