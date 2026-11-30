// NPlayerGui::CDrawAbilityButtons::~CDrawAbilityButtons() -- implicit destructor: destroy Effects (intelligent pointers, virtual element destructors), SpecialPrimitiveHandles, the embedded InteractBorderPrimitiveHandle and BackgroundPrimitiveHandle, then CDrawBase's primitive-handle vector
// Leaf: ??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00441EE0, 297 bytes, plain `ret` (thiscall). Callers: the `scalar deleting destructor' 0x00442F00 and
//   the CCountedPointer<CDrawAbilityButtons> deleter 0x004439C0.
// Callees: free 0x00BFEA14 (STLport allocator), the handles' / intelligent pointers' virtual destructor (slot 0, called with 0), the
//   primitive's virtual slots 3 and 1 in the embedded handles' inline Clear / release, ~CBaseClass 0x0099A2E0 (out of line).
// Names: Ego_r.pdb (0x00450C80) and FableWin.pdb (0x01A8D930) ??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ (HP20 NAME_FIXES). Was the address-named stand-in
//   CPrimitiveHandleSet_00441ee0 over a row-local record model (the catalog's CPSCDecalRenderer label was propagated).
// Layout (engine/NPlayerGui_CDrawAbilityButtons.h, Ego_r / FableWin members, sizeof 84 asserted): CDrawBase::PrimitiveHandles +0x1C,
//   Columns +0x28, BackgroundPrimitiveHandle +0x2C, InteractBorderPrimitiveHandle +0x34, SpecialPrimitiveHandles +0x3C, Effects +0x48.
// Shape (HP23, 2026-11-30, 0x00441CB0's form): the header's user destructor is dropped by the new opt-in
//   FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR, so VC7.1 emits the compiler-generated destructor (no vtable store, as retail)
//   out of line for CCountedPointer<CDrawAbilityButtons>::DeleteData, which alone is instantiated to make the TU emit it (R499-3b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;   // DrawButton's parameter type (engine/CEnginePrimitive2DSprite.h defines it at global scope; 0x00645292's form)
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawAbilityButtons>::DeleteData(void*);   // 0x004439C0
