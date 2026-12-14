// Byte-exact reconstruction of CTCVillage::Update @ 0x004bbbe0
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   __fastcall/__fastcall member on the inner object:
//   ecx = inner (self->m0), edx = self->m4, stack = byte value.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00449650 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@?$CVectorMap@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/EGameAction.h"
#include "engine/CVectorMap.h"
class CInputTypeBase;
typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > ControlMap;

template void ControlMap::Update();
