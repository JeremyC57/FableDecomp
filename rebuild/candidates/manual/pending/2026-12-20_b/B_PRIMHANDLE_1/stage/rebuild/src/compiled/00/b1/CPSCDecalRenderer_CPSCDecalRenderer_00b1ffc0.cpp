// NParticleEngine::CPSCDecalRenderer::~CPSCDecalRenderer() -- compiler-generated: release the mesh-decal and landscape-decal primitive handles (each tells its primitive when it was the last handle), then the inline base destructors
// Leaf: ??1CPSCDecalRenderer@NParticleEngine@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1FFC0, 175 bytes (`jmp` to the base destructor). Called by the deleting destructor 0x00B1FFA0, slot 0 of the vftable 0x012A09BC.
// Name: Ego_r.pdb + FableWin.pdb. Was ??1CPSCDecalRenderer@@UAE@XZ over local models (the class without its namespace).
// Callees: the primitive's virtual slots 3 (+0x0C, NotifyReleased) and 1 (+4, Delete at the last reference), ~CBaseClass 0x0099A2E0 (each handle's base),
//   ~CBaseClassNonCopyable 0x0099A300 (tail jump).
// Shape: retail stores no vftable of the class or of CPSCBase here, so the class has no user destructor; the members die in reverse order, each handle through
//   the engine/CEnginePrimitiveHandle.h destructor (Clear, then the counted pointer's own release).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#include "engine/CPSCDecalRenderer.h"

namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT
void DestroyRenderer(NParticleEngine::CPSCDecalRenderer* renderer) { renderer->NParticleEngine::CPSCDecalRenderer::~CPSCDecalRenderer(); }
}
