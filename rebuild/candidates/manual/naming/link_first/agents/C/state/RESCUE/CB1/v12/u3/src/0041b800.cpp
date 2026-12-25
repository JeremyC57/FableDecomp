// NUISystem::CSprite::CSprite(long id) -- the sprite component: the draggable base, a null primitive handle, rendering on, the default 2D-sprite flag
//   (2), no graphic or texture yet; then the def data is read.
// Leaf: ??0CSprite@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041B800, 106 bytes; `ret 4`. Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @
//   0x0052CC50, CBaseClass::CBaseClass() @ 0x0099A2D0, NUISystem::CSprite::GetDataFromDef() @ 0x0041AC20. Vtables 0x0122F5D4 / 0x0122F5AC / 0x0122F5A4
//   (CSprite at +0, +4, +0x18), CEnginePrimitiveHandle 0x0122F598.
// Layout: Ego_r.pdb CSprite minus 0x30 (the retail base is 0x15c bytes, as the landed CMovie ctor 0x00548350).
// Base (Codex pass 12 respell 2026-11-03): 0x0052CC50 is ??0CChangingStateComponent@NUISystem@@QAE@J@Z (catalog + Codex NAME_FIXES; the landed
//   0x0041CADC binds it so); ??0CDraggableInto@NUISystem@@QAE@J@Z is 0x00558EC0 (0x0041D21B). Handle +0x15c, Angle +0x164, Width +0x168, Height +0x16c,
//   NoRenderNextFrame +0x170, Sprite2DFlag +0x174, GraphicIndex +0x178, PTexture +0x17c (counted pointer: Data, Info).
// Shape: three vtable stores, then the members in declaration order sharing one zero register; Angle/Width/Height are left alone; GetDataFromDef is the
//   body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
CSprite::CSprite(long def)
    : CChangingStateComponent(def)
    , NoRenderNextFrame(0)
    , Sprite2DFlag(static_cast<EEngineSprite2DFlag>(2))
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
