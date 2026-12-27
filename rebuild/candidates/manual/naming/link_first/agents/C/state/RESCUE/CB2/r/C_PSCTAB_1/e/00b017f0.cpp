// NParticleEngine::CPSCRenderMesh::~CPSCRenderMesh() -- clear the mesh and trail primitive handles, then their member destructors and the base chain (CPSCBase's implicit destructor, ~CBaseClassNonCopyable tail call)
// Leaf: ??1CPSCRenderMesh@NParticleEngine@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B017F0, 272 bytes, tail `jmp`. Byte twin of ~CPSCRenderSprite 0x00AFBBD0 with the
//   handles 0x10 higher; stores vtable 0x0129F96C = NParticleEngine::CPSCRenderMesh (RTTI).
// Callees: the primitive's virtual slots 3 (+0x0C, OnLastHandleReleased(handle)) and 1 (+0x04, Destroy), ~CBaseClass
//   0x0099A2E0 (each handle's base), ~CBaseClassNonCopyable 0x0099A300 (the component base, tail call).
// Layout: Ego_r.pdb CPSCRenderMesh (0x64, retail offsets equal): CPSCBase (vptr, ParticleSystem +4, flag bits +8),
//   BankIndex +0x0c .. RenderSizeParam +0x48, PrimHandle +0x4c, ChildPrimIndex +0x54, TrailPrimHandle +0x58,
//   ChildTrailPrimIndex +0x60.
// Shape: the body is two inline `Clear()` calls (0x00AF70D0 form); each CEnginePrimitiveHandle member then runs its inline
//   destructor (vtable store, Clear, the counted pointer's own release, base). One shared zero register (ebx).
// Class (account C, 2026-12-27): engine/CPSCRenderMesh.h; the object writes the whole class table 0x0129F96C (32 slots).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CPSCRenderMesh.h"

namespace NParticleEngine {

CPSCRenderMesh::~CPSCRenderMesh()
{
    PrimHandle.Clear();
    TrailPrimHandle.Clear();
}

}
