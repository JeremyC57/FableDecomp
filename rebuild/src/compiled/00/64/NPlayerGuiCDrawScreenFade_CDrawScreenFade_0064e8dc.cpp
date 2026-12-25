// NPlayerGui::CDrawScreenFade::CDrawScreenFade(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, the full-fade-drawn flag
//   cleared, one primitive handle reserved.
// Leaf: ??0CDrawScreenFade@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064E8DC, 42 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes `push [esp+0Ch]` twice: a size TU), vector<CEnginePrimitiveHandle>::resize
//   @ 0x00443F90 (on PrimitiveHandles +0x1c, count 1). Vtable 0x0125A640 (NPlayerGui::CDrawScreenFade).
// Layout: Ego_r.pdb CDrawScreenFade (48 bytes): DrawnFullFadeOut at +0x2c, retail +0x28 (the CDrawBase vector is 12 bytes in the shipped build).
// Shape: the vtable store and the byte clear sit between the count push / `lea ecx` and the resize call.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawScreenFade.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawScreenFade::CDrawScreenFade(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList), DrawnFullFadeOut(false)
{
    PrimitiveHandles.resize(1);
}
}
