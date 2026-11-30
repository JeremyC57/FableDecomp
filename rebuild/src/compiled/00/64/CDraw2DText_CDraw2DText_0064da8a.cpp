#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDraw2DText::CDraw2DText(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, draws), this vtable, then the member list
// TextPrimitives at +0x28 constructed (STLport list: the sentinel node allocated out of line).
// Leaf: ??0CDraw2DText@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064DA8A, length 42 bytes; frame-pointer size TU (`push ebp ; mov ebp,esp`,
// pass-through `push dword ptr [ebp+0Ch]` / `[ebp+8]`): `optimize("y",off)` + `("s",on)` (HEAD's pragmas).
// Names (NF517, 2026-11-30): Ego_r.pdb + FableWin.pdb ??0CDraw2DText@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...; the landed CPlayerGui::CPlayerGui
//   0x0043B570 binds that spelling at this address (table). Was the local stand-in ??0CDraw2DText@@QAE@PAVCPlayerGui@@PAX@Z over a row-local
//   CDrawBase / CDraw2DText model whose own ??_7CDraw2DText@@6B@ slot 0 bound the made-up ?v00@CDraw2DText@@UAEXXZ (R495-2 hand line).
// Vtable 0x0125A5D0 = ??_7CDraw2DText@NPlayerGui@@6B@ (retail RTTI .?AVCDraw2DText@NPlayerGui@@): slot 0 the class's own
//   ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ (0x00646567), slot 1 CDrawBase's ?ClearPrimitives (0x00442760)
//   (rtti-vtables-full.tsv; engine/NPlayerGui_CDrawBase.h VSLOTS order).
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65 (Ego_r / FableWin; table witness 0x0064E1BE); the list
//   constructor @ 0x00655B4E.
// Form: the landed sibling 0x0064DA6E (CDrawScriptScreenText) on HP22's engine/NPlayerGui_CDraw2DText.h, with 0x00443140's preamble.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"
namespace NPlayerGui {
CDraw2DText::CDraw2DText(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(playerGui, illustrators)
{
}
}
