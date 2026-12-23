// CParticleSystem::ClearAllParticles(CEnginePrimitiveHandle*) -- runs ClearParticle on every particle of the system's particle list
// Leaf: ?ClearAllParticles@CParticleSystem@NParticleEngine@@QAEXAAVCEnginePrimitiveHandle@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF58A0, 47 bytes (`ret 4`, the handle argument unused).
// Callees: CParticleSystem::ClearParticle(const iterator&) @ 0x00AF5090.
// Label: the chunk label "ClearAllDecals" is propagated from its twin 0x00AF58D0; this one walks Particles (+0x1c)
// and calls ClearParticle, so it is the particle half.
// Shape: CParticleSystem's STLport lists are one word each in retail (Particles +0x1c, Decals +0x20). The
// iterator handed to ClearParticle lives in the `push ecx` frame slot while the walk itself runs on the node
// pointer in esi: the slot is refreshed after every step (`mov [esp+8],esi`) and the step reads the register
// copy after the call. A `for (it...; ++it) ClearParticle(it)` loop re-reads the escaped iterator from the
// frame after every call (retail was built with whole-program optimisation and knew ClearParticle leaves it
// alone); a temporary copy stores it right before the call. Walking the node and re-pointing the iterator
// object after each step is the source form that gives the retail order.
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR_ALL_PASS33
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::ClearAllParticles(CEnginePrimitiveHandle&)
{
    std::list<CParticle*>::iterator it = Particles.begin();
    std::_List_node_base* node = it._M_node;                         // retail keeps the node in a register over the call
    while (node != Particles.end()._M_node) {
        ClearParticle(it);
        node = node->_M_next;
        it._M_node = node;
    }
}
}
