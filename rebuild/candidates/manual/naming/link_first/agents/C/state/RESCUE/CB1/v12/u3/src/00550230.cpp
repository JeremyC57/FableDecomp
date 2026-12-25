// NUISystem::CMesh::~CMesh() -- 3D mesh component dtor: clear the engine primitive handle, then the handle's own destructor and
//   ~CChangingStateComponent.
// Leaf: ??1CMesh@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550230, 163 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x01249F9C / 0x01249F74 / 0x01249F6C carry RTTI `.?AVCMesh@NUISystem@@` (CUIInterface @0, CObserver @4, CActionParam
//   @0x18); rtti_bases: CMesh : CChangingStateComponent : CComponent; Ego_r.pdb has `??1CMesh@NUISystem@@UAE@XZ`.
// Callees: ~CBaseClass 0x0099A2E0 (the handle's base, out of line), NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0 (tail jump);
//   virtual calls: the primitive's NotifyReleased (slot 3) and CIVCountedPointeeBase::Delete (slot 1).
// Layout: Ego_r.pdb CMesh (0x1D4): MeshIndex +0x18C, MeshType +0x190, Handle +0x194, Height +0x19C, Width +0x1A0, Orientation +0x1A4, RotationAxis
//   +0x1BC, RotationSpeed +0x1C8, AnimationIndex +0x1CC, NoRenderNextFrame +0x1D0; retail is 0x30 lower (Handle +0x164).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
CMesh::~CMesh()
{
    Handle.Clear();
}
}
