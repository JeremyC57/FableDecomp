// C3DAnimationBuilder::CBoneInfo::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00AB34C0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBoneInfo@C3DAnimationBuilder@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB3620, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_3d_animation_builder.obj, symbol 63); one PDB set is enough. No other deleting destructor
//   calls that destructor.
// Callees: ??1CBoneInfo@C3DAnimationBuilder@@QAE@XZ 0x00AB34C0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_C3DANIMATIONBUILDER_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C3DAnimationBuilder.h"

namespace {
void EmitCBoneInfoDeletingDestructor(C3DAnimationBuilder::CBoneInfo* p)
{
    p->~CBoneInfo();
}
}
