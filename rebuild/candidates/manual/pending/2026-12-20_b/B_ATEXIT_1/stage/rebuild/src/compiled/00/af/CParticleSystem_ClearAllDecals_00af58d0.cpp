// CParticleSystem::ClearAllDecals(CEnginePrimitiveHandle*) -- runs ClearDecal on every decal of the system's decal list
// Leaf: ?ClearAllDecals@CParticleSystem@NParticleEngine@@QAEXAAVCEnginePrimitiveHandle@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF58D0, 47 bytes (`ret 4`, the handle argument unused).
// Callees: CParticleSystem::ClearDecal(const iterator&) @ 0x00AF5430.
// Label: the decal half of the 0x00AF58A0 / 0x00AF58D0 pair (walks Decals, +0x20, calling ClearDecal).
// Shape: CParticleSystem's STLport lists are one word each in retail (Particles +0x1c, Decals +0x20). The
// iterator handed to ClearDecal lives in the `push ecx` frame slot while the walk itself runs on the node
// pointer in esi: the slot is refreshed after every step (`mov [esp+8],esi`) and the step reads the register
// copy after the call. A `for (it...; ++it) ClearDecal(it)` loop re-reads the escaped iterator from the
// frame after every call (retail was built with whole-program optimisation and knew ClearDecal leaves it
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
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
void CParticleSystem::ClearAllDecals(CEnginePrimitiveHandle&)
{
    std::list<CDecal*>::iterator it = Decals.begin();
    std::_List_node_base* node = it._M_node;                         // retail keeps the node in a register over the call
    while (node != Decals.end()._M_node) {
        ClearDecal(it);
        node = node->_M_next;
        it._M_node = node;
    }
}
}
