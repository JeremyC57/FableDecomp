// Leaf: _CODA_2DSourceSetPan@8
// free two-argument `__stdcall` function (`ret 8`, ecx never read) in the 0x00C3xxxx module, the negated twin of 0x00C34050.
// Shape: the bool is widened to a mask and INVERTED (`neg al ; sbb eax,eax ; not eax ; and eax,esi`): the conditional is `accepts ? 0 : object`.
// CODA_2DSourceSetPan(CHANDLE hSource, float fPan) -- C API of the sound library: sets the pan of a 2D source
// Name (one source: GameCODA SDK 2.10, CODA/include/CODA.h). Callee: CCoda2DSource::SetPan 0x00C445C0. Virtual slot 1 is CCodaSource::Is3D, asked by the inline Get2D.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODA2DSOURCE_SETPAN_ONE
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
#include "engine/CCoda2DSource.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_2DSourceSetPan(CHANDLE hSource, float fPan)
{
    CCoda2DSource* flat = static_cast<CCodaSource*>(hSource)->Get2D();
    flat->SetPan(fPan);
}
