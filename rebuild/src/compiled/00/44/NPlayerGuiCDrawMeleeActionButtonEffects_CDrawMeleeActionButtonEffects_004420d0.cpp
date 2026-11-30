// NPlayerGui::CDrawMeleeActionButtonEffects::~CDrawMeleeActionButtonEffects() -- implicit destructor: release the melee ability def, destroy Effects (intelligent pointers, virtual element destructors), then CDrawBase's primitive-handle vector
// Leaf: ??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004420D0, 115 bytes, plain `ret` (thiscall). Callers: the CCountedPointer<CDrawMeleeActionButtonEffects>
//   deleter 0x00443AA0 (stored by Reset 0x00444B40, which CPlayerGui::CPlayerGui 0x0043B570 calls at 0x0043C25A on the `new` (0x48 bytes) +
//   ctor 0x00654258 into CPlayerGui +0x220) and the unreferenced `scalar deleting destructor' 0x00443010.
// Callees: CDefPointeeBase slot 1 (DeleteThis) through the def, each element's virtual destructor (slot 0, called with 0), free 0x00BFEA14.
// Names: FableWin.pdb ??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ (0x01A8DA30; one PDB, owner 2026-11-30). The catalog's
//   _Dest_val<...> label was propagated.
// Layout (engine/NPlayerGui_CDrawMeleeActionButtonEffects.h, Ego_d / Ego_r members, retail sizeof 0x48 asserted by the HP24 opt-in):
//   CDrawBase::PrimitiveHandles +0x1C, Effects +0x28, FlashTimer / ComboLoadingIconTimer / FlourishCounter / FlourishEffect +0x34..+0x40,
//   PMeleeAbilityDef (CDefPointer<const CMeleeCombatAbilityDef>) +0x44.
// Shape (HP24, 2026-11-30, 0x00441EE0's form): neither class declares a destructor (CDrawBase's vtable 0x0125A52C has no destructor slot),
//   so VC7.1 emits the compiler-generated destructor (no vtable store, as retail) out of line for
//   CCountedPointer<CDrawMeleeActionButtonEffects>::DeleteData, which alone is instantiated to make the TU emit it (R499-3b). Was a row-local
//   record model with a strong stand-in caller DestroyMeleeActionButtonEffects.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::DeleteData(void*);   // 0x00443AA0
