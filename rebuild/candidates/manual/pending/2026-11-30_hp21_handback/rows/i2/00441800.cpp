// NPlayerGui::CDrawHealth::~CDrawHealth() -- implicit destructor: destroy the Effects emitter-pointer vector, then CDrawBase's primitive-handle vector (virtual element destructors, then free the storage)
// Leaf: ??1CDrawHealth@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00441800, length 99 bytes, plain `ret` (thiscall).
// Callees: free @ 0x00BFEA14 (STLport allocator deallocate); the element destructors run through vtable slot 0 (`push 0 ;
//   call [vptr]`, the virtual ~CIntelligentPointer / ~CEnginePrimitiveHandle).
// Identity: its callers are the `scalar deleting destructor' 0x00442960 and the CCountedPointer<NPlayerGui::CDrawHealth> deleter
//   0x00443500, whose Reset (0x00444050) the CPlayerGui constructor uses for the member it fills with `new (0x6c) CDrawHealth`
//   (ctor 0x0064E1E4) -- the PDB's PDrawHealth. Ego_r.pdb has no ??1 names; FableWin.pdb ??1CDrawHealth@NPlayerGui@@QAE@XZ (0x01A8C940).
// Layout (engine/NPlayerGui_CDrawHealth.h, Ego_r members, sizeof 0x6c asserted): CDrawBase::PrimitiveHandles +0x1C
//   (vector<CEnginePrimitiveHandle>), Effects +0x28 (vector<CIntelligentPointer<CParticleEmitter> >, 8-byte polymorphic elements), then
//   PreviousHealth, HealthIncreaseFade (CFadeInFadeOutBase, trivial destructor) and five floats / one long (trivial).
// Shape: neither class declares a destructor (a user-declared one would store the vtable); the implicit ~CDrawHealth destroys the
//   emitter vector, then expands the implicit ~CDrawBase (each handle's virtual destructor, then the handle vector's block), and is
//   emitted out of line because it is large: CCountedPointer<CDrawHealth>::DeleteData (retail 0x00443500, 23 bytes) calls it.
// HP21 (2026-11-30, hp20_stamina_dtor's form): the row-local STLport / CBaseClass / CEnginePrimitiveHandle / CIntelligentPointer /
//   CFadeInFadeOutBase / CDrawBase / CDrawHealth models (and an unrelated CStatBase model) and the scaffolding DestroyCandidate are
//   replaced by the shared headers: engine/NPlayerGui_CDrawBase.h with the landed opt-ins FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES and
//   _IMPLICIT_DTOR (as 0x00441870), engine/NPlayerGui_CDrawHealth.h (FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28), engine/CCountedPointer.h.
//   CCountedPointer<CDrawHealth>::DeleteData alone is instantiated to make the TU emit the destructor (not graded; a whole-class
//   `template class` line would add CCountedPointer<CDrawHealth> members no landed row needs, R499-3b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHealth.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawHealth>::DeleteData(void*);   // 0x00443500
