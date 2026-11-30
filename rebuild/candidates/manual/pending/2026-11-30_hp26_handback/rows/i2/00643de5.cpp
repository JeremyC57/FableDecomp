// NPlayerGui::CDrawMiniMap::ClearPrimitivesIfNecessary() -- when the drawer is not drawing, clear the mini-map display's primitive handles; unless a region change is pending, clear the drawer's own primitives (the slot-1 virtual)
// Leaf: ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00643DE5, 36 bytes; virtual slot 0 of NPlayerGui::CDrawMiniMap's vtable 0x0125A634
//   (rtti-vtables-full.tsv); size TU (`optimize("s",on)`, HEAD's pragma). Shape: `cmp byte ptr [esi+18h],0` (CDrawBase::Drawing),
//   `lea ecx,[esi+28h] ; call` (MiniMap), `cmp byte ptr [esi+0EBh],0` (RegionChange), then the slot-1 call as a tail jump `jmp [eax+4]`.
// Names (HP26, 2026-11-30; T3 nf378): Ego_r.pdb + FableWin.pdb ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ (the new ctor
//   0x0064E83F's vftable binds it at slot 0). Was the stand-in ?ClearPrimitivesIfNecessary@CDrawMiniMap_Methods@@QAEXXZ over a local
//   CDrawMiniMap_Methods model with the stand-in callee ?Clear@MiniMapPrimitiveStorage@@QAEXXZ.
// Callees: CMiniMapDisplay::ClearPrimitiveHandles @ 0x0082A1D0 (Ego_r.pdb / FableWin.pdb ?ClearPrimitiveHandles@CMiniMapDisplay@@QAEXXZ, its
//   landed self); NPlayerGui::CDrawMiniMap::ClearPrimitives @ 0x00644660 through the vtable (slot 1).
// Layout: engine/CDrawMiniMap.h _TYPED_PASS26 (Drawing +0x18, MiniMap +0x28, RegionChange +0xeb).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP26_VIRTUALS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CDrawMiniMap.h"
namespace NPlayerGui {
void CDrawMiniMap::ClearPrimitivesIfNecessary()
{
    if (!Drawing)
        MiniMap.ClearPrimitiveHandles();
    if (!RegionChange)
        ClearPrimitives();
}
}
