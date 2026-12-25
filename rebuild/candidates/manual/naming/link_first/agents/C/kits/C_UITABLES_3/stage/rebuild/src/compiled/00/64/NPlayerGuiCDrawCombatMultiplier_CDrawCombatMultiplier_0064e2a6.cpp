// NPlayerGui::CDrawCombatMultiplier::CDrawCombatMultiplier(CPlayerGui& gui, std::vector<NPlayerGui::CDrawBase*>& drawList) -- CDrawBase(gui, drawList),
//   own vtable, then 13 primitive handles reserved.
// Leaf: ??0CDrawCombatMultiplier@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064E2A6, 38 bytes (unaligned: a size-optimised TU), thiscall `ret 8`.
// Identity (proven): NPlayerGui::CDrawCombatMultiplier::CDrawCombatMultiplier; evidence: after the NPlayerGui::CDrawBase constructor 0x0064CC65 it
//   stores vptr 0x0125A624, RTTI .?AVCDrawCombatMultiplier@NPlayerGui@@ (so it is that class's constructor); the PDB name sets hold
//   ??0CDrawCombatMultiplier@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z; its
//   only caller is the CPlayerGui constructor 0x0043B570, which builds every draw element of the HUD list; it resizes the PrimitiveHandles vector (+0x1C)
//   to 13.
// Label: the manifest's "CDrawBettingHUD" is propagated (family H090: six NPlayerGui draw-element constructors that only resize the handle vector, each
//   its own function).
// Callees: NPlayerGui::CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) 0x0064CC65 (the pass-through argument pushes of a size TU),
//   std::vector<CEnginePrimitiveHandle>::resize(size_type) 0x00443F90 (STLport `resize(n, CEnginePrimitiveHandle())` out of line).
// Layout: Ego_r.pdb NPlayerGui::CDrawBase: PlayerGui +4, PlayerManager +8, World +0xC, Component +0x10, Bank +0x14, Drawing +0x18, PrimitiveHandles
//   +0x1C (12 bytes in retail); CDrawCombatMultiplier adds no member the constructor touches.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_HUD_COMBAT_MULTIPLIER_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawCombatMultiplier.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawCombatMultiplier::CDrawCombatMultiplier(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList)
{
    PrimitiveHandles.resize(13);
}
}
