// NPlayerGui::CDrawStamina::~CDrawStamina() -- implicit destructor: destroy the IncreaseEffects and Effects emitter-pointer vectors, then CDrawBase's primitive-handle vector (virtual element destructors, then free the storage)
// Leaf: ??1CDrawStamina@NPlayerGui@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00441870, length 147 bytes, plain `ret` (thiscall).
// Callees: free @ 0x00BFEA14 (STLport allocator deallocate); the element destructors run through vtable slot 0 (`push 0 ;
// call [vptr]`, the virtual ~CIntelligentPointer / ~CEnginePrimitiveHandle).
// Label: the catalog "List_DestroyElements" is behavioural. Callers: the `scalar deleting destructor' 0x00442980 and the
// CCountedPointer<NPlayerGui::CDrawStamina> deleter 0x00443520, whose Reset (0x004440C0) the CPlayerGui constructor uses for
// the member it fills with `new (0x64) CDrawStamina` (ctor 0x0064E24F, landed) -- the PDB's PDrawStamina.
// Layout (engine/NPlayerGui_CDrawStamina.h, Ego_r members; the landed CDrawStamina ctor): CDrawBase::PrimitiveHandles +0x1C
// (vector<CEnginePrimitiveHandle>), Effects +0x28 and IncreaseEffects +0x34 (vector<CIntelligentPointer<CParticleEmitter> >,
// 8-byte polymorphic elements), PreviousStamina +0x40, PreviousMaxStamina +0x44, StaminaIncreaseFade +0x48 (trivial destructor).
// Shape: neither class declares a destructor (a user-declared one would store the vtable); the implicit ~CDrawStamina destroys
//   both emitter vectors, then expands the implicit ~CDrawBase (each handle's virtual destructor, then the handle vector's block),
//   and is emitted out of line because it is large: CCountedPointer<CDrawStamina>::DeleteData (retail 0x00443520, 23 bytes) calls it.
// HP20 (2026-11-30, the hp19_dsu_dtor form): the row-local STLport / CEnginePrimitiveHandle / CDrawBase / CDrawStamina models and
//   the scaffolding deleter DestroyDrawStamina replaced by the shared headers: engine/NPlayerGui_CDrawBase.h with the landed
//   opt-ins FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES and _IMPLICIT_DTOR (as 0x00441B90), engine/NPlayerGui_CDrawStamina.h,
//   engine/CCountedPointer.h. CCountedPointer<CDrawStamina>::DeleteData alone is instantiated to make the TU emit the destructor
//   (not graded; a whole-class `template class` line would add CCountedPointer<CDrawStamina> members no PDB set names, R499-3b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NParticleEngine { class CParticleEmitter; }          // the header names it without a declaration (no landed includer)
#include "engine/NPlayerGui_CDrawStamina.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStamina>::DeleteData(void*);   // 0x00443520
