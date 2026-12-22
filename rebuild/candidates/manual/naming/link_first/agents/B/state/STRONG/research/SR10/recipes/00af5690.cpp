// Leaf: ?DeleteDecal@CParticleSystem@NParticleEngine@@QAE?AU?$_List_iterator@PAVCDecal@NParticleEngine@@U?$_Nonconst_traits@PAVCDecal@NParticleEngine@@@std@@@std@@AAU34@@Z
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_GETDECALLIST
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDecal.h"
#include "engine/CParticleSystem.h"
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
