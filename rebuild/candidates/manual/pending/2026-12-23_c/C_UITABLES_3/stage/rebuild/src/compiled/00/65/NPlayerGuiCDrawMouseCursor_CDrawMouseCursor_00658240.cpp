// NPlayerGui::CDrawMouseCursor::CDrawMouseCursor(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, a zero cursor position,
//   then one primitive handle reserved.
// Leaf: ??0CDrawMouseCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658240, length 50 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) @ 0x0064CC65, vector<CEnginePrimitiveHandle>::resize(size_type) @
//   0x00443F90 (on PrimitiveHandles at +0x1c, count 1; the manifest label "CEnginePrimitiveRenderer::AddPrimitive" is propagated). Vtable 0x0125A814 (not
//   in rtti-vtables.tsv; the next drawer vtable after CDrawQuickAccessIconsPC 0x0125A804). PDB CDrawMouseCursor (52 bytes): Pos (C2DVector) at +0x2c,
//   retail +0x28 (the CDrawBase vector is 12 bytes in the shipped build). Shape: a speed body (the two arguments are loaded into registers before the base
//   call, not pushed through), the vtable store sits between the count push and the member call, and the two position words share the eax zero register --
//   a 2D coordinate of two 4-byte integers (C2DCoordI-style), not float stores (`fldz`/`fstp` or immediates).
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawMouseCursor.h"
namespace NPlayerGui {
CDrawMouseCursor::CDrawMouseCursor(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList), Pos(0.0f, 0.0f)
{
    PrimitiveHandles.resize(1);
}
}
