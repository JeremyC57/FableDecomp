// NUISystem::CZoomingComponent::CZoomingComponent(long owner) -- CChangingStateComponent(owner), the three vtables of this class, InputDelay and ScrollingSpeed cleared, then GetDataFromDef()
// Leaf: ??0CZoomingComponent@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546B00, 60 bytes. Manifest label "CScrollBarOutside::CScrollBarOutside"
// is propagated from the byte-similar shell; the vtables 0x01247DC4 / 0x01247DA0 / 0x01247D98 are
// NUISystem::CZoomingComponent (rtti-vtables.tsv).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50 (as in the landed
// CParticleEffect 0x00544010; manifest "CDraggableInto"), GetDataFromDef @ 0x00546AA0 (on `this`, in the
// body; manifest "CTextContainer::GetDataFromDef" is propagated).
//
// Shape: base constructor, `xor eax,eax ; mov ecx,esi`, the three vtable stores, two zero stores from the
// shared register (the float zeroes of an init list share the integer zero register here, like the
// landed CDraggable's PositionBeforeDrag), then the body call. LastInputTime, the three C2DVectors and the
// two flags are left to GetDataFromDef.
// Retail layout = Ego_r.pdb minus 0x30 (retail CChangingStateComponent 0x15C bytes, PDB 0x18C):
// LastInputTime +0x15C, ZoomCenter +0x160, MinZoom +0x168, MaxZoom +0x170, Panning +0x178, Zooming +0x179,
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CZoomingComponent.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
// inline here, so that the deleting destructor of this unit expands it as 0x00546C20 does
FABLE_FORCEINLINE CZoomingComponent::~CZoomingComponent()
{
    CManager::GetInstance()->RemoveObserver(this);
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks

CZoomingComponent::CZoomingComponent(long def)
    : CChangingStateComponent(def)
    , InputDelay(0.0f)
    , ScrollingSpeed(0.0f)
{
    GetDataFromDef();
}
}
