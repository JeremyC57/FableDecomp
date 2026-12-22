// NCameraModes::CPhysicsForceModelBase::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00850360, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPhysicsForceModelBase@NCameraModes@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008503F0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/cm_move_on_cylinder.obj, symbol 59); one PDB set is enough.
// Callees: ??1CPhysicsForceModelBase@NCameraModes@@QAE@XZ 0x00850360, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_DTOR_DECL
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace {
void EmitCPhysicsForceModelBaseDeletingDestructor(NCameraModes::CPhysicsForceModelBase* p)
{
    p->~CPhysicsForceModelBase();
}
}
