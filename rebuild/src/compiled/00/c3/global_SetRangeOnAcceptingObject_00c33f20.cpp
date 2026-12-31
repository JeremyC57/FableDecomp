// Leaf: _CODA_3DSourceSetDistanceCallback@12
// the body is a free three-argument `__stdcall` function (`ret 0Ch`, ecx never read) in the 0x00C3xxxx module, not a creature action.
// Callees: the object's virtual slot 1 (bool result), the setter @ 0x00C417A0 (`mov [this+1D0h],a ; mov [this+1D4h],b ; or [this+1D8h],40000h`; its
// Shape: the bool is widened to a mask (`neg al ; sbb eax,eax ; and eax,esi`) and the setter's `this` is the masked pointer -- a conditional cast
// (`accepts ? object : 0`) whose result is then used as the call target; the second argument is pushed before the mask is formed.
// CODA_3DSourceSetDistanceCallback(CHANDLE hSource, callback, unsigned int nData) -- C API of the sound library: sets the distance callback of a 3D source and its data word.
// Name (one source: GameCODA SDK 2.10, CODA/include/CODA.h). Virtual slot 1 is CCodaSource::Is3D, asked by the inline Get3D.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
#include "engine/CCoda3DSource.h"
#include "engine/CodaPositionApi.h"

struct CRangedObject {
    void SetRange(long first, long last);   // 0x00C417A0 (stores +0x1d0 / +0x1d4 and sets bit 18 of +0x1d8)
};

extern "C" void FABLE_STDCALL CODA_3DSourceSetDistanceCallback(CHANDLE hSource, float (FABLE_STDCALL *pfnCallback)(void*, void*, float, unsigned int), unsigned int nData)
{
    CCoda3DSource* spatial = static_cast<CCodaSource*>(hSource)->Get3D();
    reinterpret_cast<CRangedObject*>(spatial)->SetRange((long)pfnCallback, nData);
}
