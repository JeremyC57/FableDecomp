// CCodaRefCounter::DecRefCount() -- drop one reference from a GameCODA buffer: the count at +0x0C falls by one unless it is already zero
// Leaf: ?DecRefCount@CCodaRefCounter@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C5F0, 12 bytes (+ int3 padding), thiscall, plain `ret`.
// Name: GameCODA SDK 2.10 CODAApi.lib CodaRefCounter.obj ?DecRefCount@CCodaRefCounter@@QAEXXZ (10 bytes, 8b0185c07403488901c3): the same
//   body on the count at +0x00. Retail reads +0x0C because Fable's GameCODA build derives the counter from CCodaObject (engine/CSalBuffer.h
//   opt-in FABLE_RETAIL_CCODAREFCOUNTER_OBJECT: ctor 0x00C3C590, vftable 0x012B5860, dtor 0x00C3C5C0). One source, descriptive line (the
//   body differs from the SDK's by the member offset). Its five retail call sites (CCodaSource::CreateQueue 0x00C43EDE, SetBuffer 0x00C43E83,
//   Release 0x00C4419F, CCodaBufferQueue::RemoveBuffer 0x00C44292, Flush 0x00C443F1) match the SDK's DecRefCount sites. Was the made-up
//   fastcall ?SetQuestPersistentFlagImpl@CItem@@QAIX_N@Z (manifest label CItem propagated).
// Model: engine/CSalBuffer.h with the add-only opt-ins FABLE_RETAIL_CSALSW_UPDATE_PASS30 / FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 (the
//   buffer types) and FABLE_RETAIL_CCODAREFCOUNTER_OBJECT.
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"

void CCodaRefCounter::DecRefCount()
{
    if (m_uiRefCount != 0)
        m_uiRefCount--;
}
