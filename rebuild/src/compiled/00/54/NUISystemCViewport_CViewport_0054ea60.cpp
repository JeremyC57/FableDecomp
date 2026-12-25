// NUISystem::CViewport::CViewport(const CViewport& other) -- copy constructor: copy the changing-state component base, then start a fresh viewport
//   (empty primitive handle, no fake children, graphic index 0) and reload its data from the def.
// Leaf: ??0CViewport@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0054EA60, 96 bytes, thiscall `ret 4`.
// Callees: CChangingStateComponent(const CChangingStateComponent&) 0x0052CCA0, CBaseClass::CBaseClass() 0x0099A2D0 (the handle's root),
//   CViewport::GetDataFromDef() 0x0054E5D0 (Ego_r.pdb ?GetDataFromDef@CViewport@NUISystem@@QAEXXZ; landed at that address under that name).
// Shape: the base copy, the three vptrs, then the members in declaration order: Handle (inline CEnginePrimitiveHandle(): root ctor on `lea
//   edi,[esi+15Ch]`, vtable 0x0122F598, Data = 0), the empty STLport FakeChildren vector, GraphicIndex = 0, then GetDataFromDef().
// Layout: retail CChangingStateComponent is 0x15C bytes (RTTI bases CUIInterface @0, CObserver @4, CActionParam @0x18); CViewport members at Ego_r.pdb
//   offset - 0x30: Handle +0x15C, FakeChildren +0x164 (STLport vector, 12 bytes), GraphicIndex +0x170.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CViewport.h"
namespace NUISystem {
CViewport::CViewport(const CViewport& other)
    : CChangingStateComponent(other)
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
