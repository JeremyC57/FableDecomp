// CCodaRefCounter::IncRefCount() -- take one more reference on a GameCODA buffer: the count at +0x0C rises by one; at the 0xFFFFFFFF limit
//   the context records error -6 and the call fails
// Leaf: ?IncRefCount@CCodaRefCounter@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C5D0, 30 bytes (+ int3 padding), thiscall, plain `ret`, returns bool.
// Name: GameCODA SDK 2.10 CODAApi.lib CodaRefCounter.obj ?IncRefCount@CCodaRefCounter@@QAE_NXZ (28 bytes; relocations CODA and
//   CCodaContext::SetError): the same body on the count at +0x00. Retail reads +0x0C because Fable's GameCODA build derives the counter from
//   CCodaObject (engine/CSalBuffer.h opt-in FABLE_RETAIL_CCODAREFCOUNTER_OBJECT). One source, descriptive line (the body differs from the
//   SDK's by the member offset). Its two retail call sites (CCodaSource::SetBuffer 0x00C43E73, CCodaBufferQueue::AddBuffer 0x00C444FB) match
//   the SDK's IncRefCount sites. Was the made-up free fastcall ?CCreatureAction_FireMissileWeapon_FrameUpdate@@YI_NPAVCCreatureAction_FireMissileWeapon@@@Z.
// Callees: CCodaContext::SetError 0x00C3D090 on the context 0x0143BB58 (?CODA@@3VCCodaContext@@A, as landed rows 0x00C35E30 / 0x00C33690
//   bind it; the SDK relocation at the same site).
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#include "engine/CSalBuffer.h"
#include "engine/CCodaContext.h"
extern CCodaContext CODA;                      // 0x0143BB58 (declared by the header only under the CREATE3D profile)

bool CCodaRefCounter::IncRefCount()
{
    if (m_uiRefCount < 0xFFFFFFFF) {
        m_uiRefCount++;
        return true;
    }
    CODA.SetError(-6);
    return false;
}
