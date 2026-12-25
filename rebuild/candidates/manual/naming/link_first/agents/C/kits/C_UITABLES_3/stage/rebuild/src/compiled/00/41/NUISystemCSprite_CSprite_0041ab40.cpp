// NUISystem::CSprite::~CSprite() -- sprite component dtor: clear the engine primitive handle, then the member dtors (the texture counted pointer, the
//   handle) and ~CChangingStateComponent.
// Leaf: ??1CSprite@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041AB40, 218 bytes, tail jump to the base destructor.
// Identity: the three vtable stores 0x0122F5D4 / 0x0122F5AC / 0x0122F5A4 all carry RTTI `.?AVCSprite@NUISystem@@` (CUIInterface @0, CObserver @4,
//   CActionParam @0x18 per rtti_bases: CSprite : CChangingStateComponent : CComponent); Ego_r.pdb has `??1CSprite@NUISystem@@UAE@XZ`, and the landed
//   caller 0x0054C360 binds that spelling.
// Callees: ~CBaseClass 0x0099A2E0 (the handle's base, out of line), operator delete 0x00BFE9BC (the counted pointer's info block),
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0 (tail jump); virtual calls: the primitive's NotifyReleased (slot 3) and
//   CIVCountedPointeeBase::Delete (slot 1), the info block's DeleteData.
// Layout: Ego_r.pdb CSprite: Handle (CEnginePrimitiveHandle) +0x15C, Angle +0x164, Width +0x168, Height +0x16C, NoRenderNextFrame +0x170, Sprite2DFlag
//   +0x174, GraphicIndex +0x178, PTexture (CCountedPointer<CTexture>) +0x17C/+0x180.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
CSprite::~CSprite()
{
    Handle.Clear();
}
}
