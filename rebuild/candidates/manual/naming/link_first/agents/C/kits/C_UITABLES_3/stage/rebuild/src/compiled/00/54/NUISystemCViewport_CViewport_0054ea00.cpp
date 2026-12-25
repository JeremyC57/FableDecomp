// NUISystem::CViewport::CViewport(long owner) -- CChangingStateComponent(owner), the three vtables of this class, the primitive handle at +0x15c, the
//   empty fake-child vector and the cleared word at +0x170, then InitialiseFromDef().
// Leaf: ??0CViewport@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054EA00, length 96 bytes.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50 (the landed CParticleEffect constructor's base),
//   CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's base), the body call @ 0x0054E5D0 (manifest "CParticleEffect::GetDataFromDef" is propagated; the
//   same position as the landed 0x00544010's GetDataFromDef -- reads the def through `this`).
// Shape: after the base call the three vtable stores, then the member objects in declaration order: the handle (out-of-line CBase constructor on `lea
//   edi,[esi+15Ch]`, its vtable, its pointer zeroed), the 12-byte vector's inline constructor (three zero stores), the plain word at +0x170, then the body
//   call.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CViewport.h"
namespace NUISystem {
CViewport::CViewport(long def)
    : CChangingStateComponent(def)
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
