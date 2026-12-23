// CParticleSystem::DeleteDecal(iterator&) -- clears the decal at the iterator, destroys and frees it, unlinks and frees its list node, decrements the live-decal count and returns the iterator to the next decal
// Leaf: ?DeleteDecal@CParticleSystem@NParticleEngine@@QAE?AU?$_List_iterator@PAVCDecal@NParticleEngine@@U?$_Nonconst_traits@PAVCDecal@NParticleEngine@@@std@@@std@@AAU34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF5690, 78 bytes (`ret 8`: the hidden result pointer and the iterator reference).
// Callees: CParticleSystem::ClearDecal @ 0x00AF5430, NParticleEngine::CDecal::~CDecal @ 0x00AF7C10 (labelled
// "Catch@0047e8cc", propagated), CDecal::operator delete @ 0x00AF8AD0 (a `__fastcall` free-list push of the decal
// pool), free @ 0x00BFEA14 (the node).
// Shape: as DeleteParticle (0x00AF5330) with a non-polymorphic CDecal: `delete decal` is the null test, the
// out-of-line destructor and the class's static `__fastcall operator delete`, the decal held in ebx across both.
// NoActiveDecals (+0x4c, PDB +0x68) is decremented with a load/dec/store after the node is freed.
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
#include "engine/CDecal.h"

namespace NParticleEngine {
std::list<CDecal*>::iterator CParticleSystem::DeleteDecal(std::list<CDecal*>::iterator& it)
{
    ClearDecal(it);
    delete *it;
    std::list<CDecal*>::iterator next = Decals.erase(it);
    --NoActiveDecals;
    return next;
}
}
