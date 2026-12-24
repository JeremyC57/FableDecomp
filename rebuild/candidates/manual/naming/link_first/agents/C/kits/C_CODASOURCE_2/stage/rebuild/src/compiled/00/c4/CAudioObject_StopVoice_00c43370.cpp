// CCodaSource::ReleaseEnvelopes(CREFTIME rtRelease) -- let the voice release its envelopes at the given time
// Leaf: ?ReleaseEnvelopes@CCodaSource@@QAEX_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43370, 21 bytes, thiscall `ret 8`. Only caller: the C API wrapper 0x00C35C50.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 21 bytes in the SDK too.
// Virtual call: slot 12 of CSalVoice, ReleaseEnvelopes.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

void CCodaSource::ReleaseEnvelopes(CREFTIME rtRelease)
{
    m_pVoice->ReleaseEnvelopes(rtRelease);
}
