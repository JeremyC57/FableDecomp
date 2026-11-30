// NPlayerGui::CDrawMiniMap::ClearPrimitives() -- clear every primitive handle the drawer owns (`for_each(PrimitiveHandles, mem_fun_ref(&CEnginePrimitiveHandle::Clear))`)
// Leaf: ?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00644660, 23 bytes. Virtual slot 1 of NPlayerGui::CDrawMiniMap's vtable 0x0125A634 (the only
//   reference); Ego_r.pdb / FableWin.pdb ?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ.
// Callees: SGI for_each<CEnginePrimitiveHandle*, mem_fun_ref_t<void, CEnginePrimitiveHandle> > @ 0x0043F360 (/Gr `__fastcall`: hidden result
//   in ecx, first in edx, last and the 4-byte functor on the stack), CEnginePrimitiveHandle::Clear @ 0x0041BE70 (pushed as the functor's
//   pointer-to-member constant). Same for_each spelling as the landed CDrawQuickAccessIcons::ClearPrimitivesIfNecessary 0x0064D62F.
// Layout (HP26, 2026-11-30): engine/CDrawMiniMap.h _TYPED_PASS26 on CDrawBase (PrimitiveHandles +0x1c, STLport 12-byte vector), replacing the
//   row-local CDrawMiniMap / CRetailHandleVector model; the slot is declared by the HP26_VIRTUALS opt-in.
// Shape: /Os TU without a frame pointer (`optimize("s",on)`; the unaligned NPlayerGui module): the dropped functor result lives in the one
//   `push ecx` frame word whose address is the hidden result pointer, `pop ecx ; ret`.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP26_VIRTUALS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CDrawMiniMap.h"
namespace NPlayerGui {
void CDrawMiniMap::ClearPrimitives()
{
    std::for_each(PrimitiveHandles.begin(), PrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
}
}
