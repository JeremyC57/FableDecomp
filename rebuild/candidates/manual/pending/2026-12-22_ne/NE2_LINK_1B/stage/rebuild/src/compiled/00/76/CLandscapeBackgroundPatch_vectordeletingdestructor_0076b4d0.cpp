// std::vector<ParticleAndEndPoints>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0076B0E0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076B4D0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_object_augmentations.obj, symbol 563); one PDB set is enough.
// Callees: ??1?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@QAE@XZ 0x0076B0E0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/ParticleAndEndPoints.h"
typedef std::vector<ParticleAndEndPoints> TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
