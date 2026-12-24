// CODA_SourceSetLevelEnvelope(CHANDLE hSource, const _CLEVELENVELOPE* pcEnvelope) -- C API of the sound library: sets the level envelope of a source
// Leaf: _CODA_SourceSetLevelEnvelope@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35B30, 17 bytes, __stdcall (`ret 8`).
// Name (descriptive, one source: GameCODA SDK 2.10, CODA/lib/Win32/CODAApi.lib, object ApiSource.obj; prototype in CODA/include/CODA.h line 816). It fits by its callee: both bodies hand the second argument to
//   CCodaSource::SetLevelEnvelope (0x00C43000). There is no other mark. The SDK build first checks the handle through its class table, retail does not, so the
//   bytes differ.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceSetLevelEnvelope(CHANDLE hSource, const _CLEVELENVELOPE* pcEnvelope)
{
    static_cast<CCodaSource*>(hSource)->SetLevelEnvelope(pcEnvelope);
}
