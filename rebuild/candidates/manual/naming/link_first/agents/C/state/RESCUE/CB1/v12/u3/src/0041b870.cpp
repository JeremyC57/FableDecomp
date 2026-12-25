// NUISystem::CSprite::CSprite(const CSprite& other) -- copy constructor: copy the changing-state component base, then start a fresh sprite (empty
//   primitive handle, default flags, no texture) and reload its data from the def.
// Leaf: ??0CSprite@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0041B870, 106 bytes, __`ret 4`.
// Identity (proven): stores CSprite's three vtables 0x0122F5D4 / 0x0122F5AC / 0x0122F5A4 (RTTI NUISystem::CSprite) after calling
//   CChangingStateComponent's copy constructor 0x0052CCA0 (it stores the CChangingStateComponent vtables 0x01245DE4 / 0x01245DBC).
// Callers: the copy constructors of its derived classes (CListArrow 0x0054C200 passes its own argument through), plus CSlider / CMorphingSprite /
//   CMouseCursor constructors.
// Callees: CChangingStateComponent(const CChangingStateComponent&) @ 0x0052CCA0, CBaseClass::CBaseClass() @ 0x0099A2D0 (the handle's root),
//   CSprite::GetDataFromDef() @ 0x0041AC20.
// Shape: a user copy constructor that copies only the base: Handle is default-constructed (inline CEnginePrimitiveHandle(): root ctor call, vtable
//   0x0122F598, Data = 0), NoRenderNextFrame = false, Sprite2DFlag = 2, GraphicIndex = 0, PTexture = {0, 0}, then GetDataFromDef(). Angle / Width / Height
//   are left to the def load.
// Layout: retail CChangingStateComponent is 0x15C bytes (RTTI bases CUIInterface @0, CObserver @4, CActionParam @0x18); CSprite members at Ego_r.pdb
//   offset - 0x30 (STLport containers in the bases): Handle +0x15C, Angle +0x164, Width +0x168, Height +0x16C, NoRenderNextFrame +0x170, Sprite2DFlag
//   +0x174, GraphicIndex +0x178, PTexture +0x17C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
CSprite::CSprite(const CSprite& other)
    : CChangingStateComponent(other)
    , NoRenderNextFrame(0)
    , Sprite2DFlag(static_cast<EEngineSprite2DFlag>(2))
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
