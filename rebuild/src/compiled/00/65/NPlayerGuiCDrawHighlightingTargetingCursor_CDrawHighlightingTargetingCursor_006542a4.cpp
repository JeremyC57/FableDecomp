// NPlayerGui::CDrawHighlightingTargetingCursor::CDrawHighlightingTargetingCursor(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, illustrators), own vtable, a null targeted-thing pointer, opaque black colour, zero widths / steps / cursor type, then two primitive handles reserved
// Leaf: ??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006542A4, length 83 bytes; size TU without a frame pointer (`optimize("s",on)`, HEAD's pragma).
// Names (HP28, 2026-11-30): Ego_r.pdb + FableWin.pdb ??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...; the landed
//   CPlayerGui::CPlayerGui 0x0043B570 binds that spelling at this address (table; engine/NPlayerGui_CDrawHighlightingTargetingCursor.h HP27_DECLS).
//   Was the local stand-in ??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z over a row-local CDrawBase / class model.
// Vtable 0x0125A720 = ??_7CDrawHighlightingTargetingCursor@NPlayerGui@@6B@: CDrawBase's two virtuals (0x00644627, 0x00442760; rtti-vtables-full.tsv;
//   engine/NPlayerGui_CDrawBase.h VSLOTS order; no override).
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65, CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) @ 0x004A96F0
//   (null), vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (+0x1c, 2).
// Layout: engine/NPlayerGui_CDrawHighlightingTargetingCursor.h (PTargetedThing +0x28, CurrentColour +0x30 (R +0x32, G +0x31, B +0x30, A +0x33:
//   CRGBColour(r, g, b, a) stores R, G, B, A in that order), CurrentWidthScreenSpace +0x34, CurrentWidthWorldSpace +0x38, CurrentFadeStep +0x3c,
//   Width +0x40, CursorType +0x44).
// Form: NF517 K1 (0x0064DA8A) / HP26 0x0064E83F on the shared headers.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_HP27_DECLS
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHighlightingTargetingCursor.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawHighlightingTargetingCursor::CDrawHighlightingTargetingCursor(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), PTargetedThing(0), CurrentColour(0, 0, 0, 0xff), CurrentWidthScreenSpace(0.0f),
      CurrentWidthWorldSpace(0.0f), CurrentFadeStep(0), Width(0), CursorType(HIGHLIGHTING_CURSOR_NONE)
{
    PrimitiveHandles.resize(2);
}
}
