// NPlayerGui::CDrawHealth::ClearEffects() -- clear the drawer's particle effects through the static CDrawBase::ClearEffects(vector&)
// Leaf: ?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00644644, `add ecx,28h ; jmp 0x006445BA`.
// Name: Ego_r.pdb 0x006876F5 + FableWin.pdb 0x020DB1AD ?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ (public, non-virtual; Ego_r puts the
//   CDrawHealth / CDrawStamina pair 8 bytes apart, as retail 0x00644644 / 0x0064464C); retail calls it from 0x00437A30, 0x00438230 and
//   0x00439070 (rel32), and the landed 0x00438230 binds this spelling at this address (reloc_bindings). Was the placeholder
//   ?GetTarget_00644644@CClass_00644644@@UAEPAVCBaseObject@@XZ (NF177, q11775).
// Form (NF516, HP21 DEBT / research HOLDS: one address, one name): this row defined the member strongly over a local CDrawHealth model,
//   while 0x00647AB4 (Draw) emits the same symbol as a pick-any COMDAT from engine/NPlayerGui_CDrawHealth.h's in-class body
//   (FABLE_RETAIL_CDRAWHEALTH_ORIGINAL_EFFECTS_PASS28; pk EQ 8 v 8 here, not leaf-referenced), so the link reported a duplicate. The row now
//   takes the class from that shared header (the preamble of the landed 0x00441800) and emits the header's inline body pick-any
//   (RHP1-1 / RHP1-3): one body for the name, wherever the linker picks it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CLEAREFFECTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#define FABLE_RETAIL_CDRAWHEALTH_ORIGINAL_EFFECTS_PASS28
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHealth.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the header's inline NPlayerGui::CDrawHealth::ClearEffects, compiled
//   with inline expansion off, so this object emits the member as a pick-any COMDAT (the row's leaf). Internal to this TU.
#pragma inline_depth(0)
void UseClearEffects(NPlayerGui::CDrawHealth& drawer)
{
    drawer.ClearEffects();
}
#pragma inline_depth()
}
