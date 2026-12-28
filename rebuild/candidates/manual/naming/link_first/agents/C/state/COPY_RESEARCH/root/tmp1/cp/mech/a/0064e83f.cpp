// NPlayerGui::CDrawMiniMap::CDrawMiniMap(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, illustrators), own vtable, the mini-map display built, enabled/active flags set and alpha opaque, three fades built, empty region-exit vector, the display initialised with the GUI def's world resolution and nine primitive handles reserved
// Leaf: ??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064E83F, length 157 bytes; size TU (`optimize("s",on)`, HEAD's pragma).
// Names (HP26, 2026-11-30): Ego_r.pdb + FableWin.pdb ??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@...; the landed CPlayerGui::CPlayerGui
//   0x0043B570 binds that spelling at this address (table). Was the local stand-in ??0CDrawMiniMap@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z over a
//   row-local CDrawBase / CDrawMiniMap model whose ??_7CDrawMiniMap@NPlayerGui@@6B@ slot 0 bound the made-up ?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ
//   (R495-2 hand line).
// Vtable 0x0125A634 = ??_7CDrawMiniMap@NPlayerGui@@6B@ (retail RTTI .?AVCDrawMiniMap@NPlayerGui@@): slot 0 the class's own
//   ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ (0x00643DE5), slot 1 its own ?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ
//   (0x00644660) (rtti-vtables-full.tsv; engine/NPlayerGui_CDrawBase.h VSLOTS order, engine/CDrawMiniMap.h HP26_VIRTUALS).
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65, CMiniMapDisplay::CMiniMapDisplay() @ 0x0082A460,
//   CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 (x3), CPlayerGui::PeekGuiDef @ 0x00438570, CMiniMapDisplay::Initialise(float)
//   @ 0x0082A310, vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (+0x1c, 9).
// Layout: engine/CDrawMiniMap.h _TYPED_PASS26 (retail offsets: MiniMap +0x28, Enabled +0xe8, Active +0xe9, OldActive +0xea, RegionChange
//   +0xeb, Alpha +0xec, ScreenBox +0xf0 (left uninitialised), FadeInOut +0x100, TextFadeInOut +0x11c, ScreenPosFadeInOut +0x138, RegionExits
//   +0x154); CPlayerGuiDef::MiniMapWorldResolution +0x980.
// Form: NF517 K1 (0x0064DA8A) on the shared headers.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_INITIALISE
#define FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP25_DECLS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP26_VIRTUALS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#include "fable_string.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CDrawMiniMap.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawMiniMap::CDrawMiniMap(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), Enabled(true), Active(true), OldActive(true), RegionChange(false), Alpha(0xff)
{
    MiniMap.Initialise(CPlayerGui::PeekGuiDef().MiniMapWorldResolution);
    PrimitiveHandles.resize(9);
}
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
