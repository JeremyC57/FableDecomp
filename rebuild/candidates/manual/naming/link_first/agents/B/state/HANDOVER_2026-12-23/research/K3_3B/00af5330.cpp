// NParticleEngine::CParticleSystem::DeleteParticle(iterator&) -- clears the particle at the iterator, deletes it, unlinks and frees its list node, decrements the live-particle count and returns the iterator to the next particle
// Leaf: ?DeleteParticle@CParticleSystem@NParticleEngine@@QAE?AU?$_List_iterator@PAVCParticle@NParticleEngine@@U?$_Nonconst_traits@PAVCParticle@NParticleEngine@@@std@@@std@@AAU34@@Z
// Naming wave 35c: FableWin.pdb + Ego_r.pdb ?DeleteParticle@CParticleSystem@NParticleEngine@@QAE?AV?$_List_iterator@V?$_List_val@PAVCParticle@NParticleEngine@@V?$allocator@PAVCParticle@NParticleEngine@@@std@@@std@@@std@@AAV34@@Z: the class is NParticleEngine::CParticleSystem and the
//   iterator is the PDB's std::_List_iterator<std::_List_val<CParticle*, std::allocator<CParticle*> > > (class-keyed, as the FableWin.pdb
//   ?ClearParticle@CParticleSystem@NParticleEngine@@QAEXAAV?$_List_iterator@...@Z callee spells it); was a global `struct CParticleSystem`
//   with a local list iterator (old file CParticleSystem_DeleteParticle_00af5330.cpp). Same bytes.
// The iterator is spelled as STLport has it now (_List_iterator<T, _Nonconst_traits<T> >), the spelling of the landed ClearParticle 0x00AF5090.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF5330, 68 bytes (`ret 8`: the hidden result pointer and the iterator reference).
// Callees: CParticleSystem::ClearParticle @ 0x00AF5090, the particle's virtual scalar deleting destructor (slot 0,
// `push 1 ; call [edx]`), free @ 0x00BFEA14 (the node).
// Shape: the iterator is a 4-byte class (user constructor) returned through the hidden pointer, written last
// (`mov [eax],esi`). The node is re-read from the iterator after the delete (the virtual call may alias it), then
// the STLport `erase(iterator)` is inlined: next/prev loaded, prev->next then next->prev stored, the node freed.
// NoActiveParticles (+0x48, PDB +0x64) is decremented with a load/dec/store after the free.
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
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"

namespace NParticleEngine {
std::list<CParticle*>::iterator CParticleSystem::DeleteParticle(std::list<CParticle*>::iterator& it)
{
    ClearParticle(it);
    delete *it;
    std::list<CParticle*>::iterator next = Particles.erase(it);
    --NoActiveParticles;
    return next;
}
}
