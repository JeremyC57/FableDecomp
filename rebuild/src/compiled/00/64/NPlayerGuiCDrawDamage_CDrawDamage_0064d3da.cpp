#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDrawDamage::CDrawDamage(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, illustrators), this vtable, then the DamageValues
// list at +0x28 constructed (STLport list: the 0x14-byte sentinel node allocated by the list base out of line).
// Leaf: ??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064D3DA, length 42 bytes; frame-pointer size TU (`push ebp ; mov ebp,esp`, the allocator
//   temporary homed at [ebp+0Fh]): `optimize("y",off)` + `("s",on)` (HEAD's pragmas).
// Names (HP28, 2026-11-30): Ego_r.pdb + FableWin.pdb ??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...; the landed CPlayerGui::CPlayerGui
//   0x0043B570 binds that spelling at this address (table; engine/NPlayerGui_CDrawDamage.h HP27_DECLS). Was the local stand-in
//   ??0CDrawDamage@@QAE@PAVCPlayerGui@@PAX@Z over a row-local CDrawBase / CDrawDamage model (global scope, local `virtual void v00()`).
// Vtable 0x0125A5A4 = ??_7CDrawDamage@NPlayerGui@@6B@ (retail RTTI .?AVCDrawDamage@NPlayerGui@@): CDrawBase's two virtuals, slot 0
//   ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ (0x00644627), slot 1 ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ (0x00442760)
//   (rtti-vtables-full.tsv; engine/NPlayerGui_CDrawBase.h VSLOTS order; no override).
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65, _List_base<SDamageValue>(const allocator&) @ 0x00655B18.
// Layout: engine/NPlayerGui_CDrawDamage.h (DamageValues +0x28, sizeof 0x2c).
// Form: NF517 K1 (0x0064DA8A) on the shared headers; FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE keeps the list base ctor out of line (as 0x0064F659).
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_DECLS
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawDamage.h"
namespace NPlayerGui {
CDrawDamage::CDrawDamage(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators)
{
}
}
