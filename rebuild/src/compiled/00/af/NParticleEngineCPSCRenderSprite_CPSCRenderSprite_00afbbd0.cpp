// NParticleEngine::CPSCRenderSprite::~CPSCRenderSprite() -- clear the sprite and trail primitive handles, then their member destructors and the base chain (CPSCBase's implicit destructor, ~CBaseClassNonCopyable tail call)
// Leaf: ??1CPSCRenderSprite@NParticleEngine@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFBBD0, 272 bytes, tail `jmp`.
// Identity: this body stores class table
//   0x0129F67C = NParticleEngine::CPSCRenderSprite (RTTI) and uses its handles (Ego_r.pdb PrimHandle +0x3c,
//   TrailPrimHandle +0x48); the real ~CPSCRenderMesh is 0x00B017F0.
// Callees: the primitive's virtual slots 3 (+0x0C, OnLastHandleReleased(handle)) and 1 (+0x04, Destroy), ~CBaseClass
//   0x0099A2E0 (each handle's base), ~CBaseClassNonCopyable 0x0099A300 (the component base, tail call).
// Layout: Ego_r.pdb CPSCRenderSprite (0x54, retail offsets equal): CPSCBase (vptr, ParticleSystem +4, flag bits +8),
//   SpriteBankIndex +0x0c .. ChildPrimIndex +0x44, TrailPrimHandle +0x48, ChildTrailPrimIndex +0x50.
// Shape: the body is two inline `Clear()` calls (0x00AF70D0 form); each CEnginePrimitiveHandle member then runs its inline
//   destructor (vtable store, Clear, the counted pointer's own release, base). One shared zero register (ebx).
// Class (account C, 2026-12-27): engine/CPSCRenderSprite.h; the object writes the whole class table 0x0129F67C (32 slots).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCRENDERSPRITE_ALLOC
#define FABLE_RETAIL_CPSCRENDERSPRITE_OVERRIDES
#define FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24
#include "engine/CPSCRenderSprite.h"

namespace NParticleEngine {

CPSCRenderSprite::~CPSCRenderSprite()
{
    PrimHandle.Clear();
    TrailPrimHandle.Clear();
}

}
