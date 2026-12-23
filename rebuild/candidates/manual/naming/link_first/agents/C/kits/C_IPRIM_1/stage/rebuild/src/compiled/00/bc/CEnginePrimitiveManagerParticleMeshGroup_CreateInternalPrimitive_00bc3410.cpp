// CEnginePrimitiveManagerParticleMeshGroup::CreateInternalPrimitive(type) -- allocates the particle-mesh group (vftable 0x012A61FC) or one particle mesh (vftable 0x012A6184); null for any other type
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerParticleMeshGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC3410, 189 bytes.
// Model: the primitives are the shared headers' classes with their retail virtual functions and compiler-made destructors; only the constructor bodies, expanded in retail, are defined here.
// Pick-any: ??0?$_List_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x0053DCD0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveEnums.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_ORIGINAL_TYPES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#define FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLEMESHGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEMESH_CLASS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEMESHGROUP_CLASS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEngineInternalPrimitiveParticleMeshGroup.h"
#include "engine/CEngineInternalPrimitiveParticleMesh.h"
#include "engine/CEnginePrimitiveManagerParticleMeshGroup.h"
namespace std {
template<> _List_base<long, allocator<long> >::~_List_base();     // 0x0042AB73
}

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup::CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType type, unsigned long flags)
    : CEngineInternalPrimitiveBase(type, flags) { }

inline CEngineInternalPrimitiveParticleMesh::~CEngineInternalPrimitiveParticleMesh() { }     // expanded in retail (0x00BC3B20)

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleMeshGroup::CEngineInternalPrimitiveParticleMeshGroup()
    : CEngineInternalPrimitiveParticleGroup(ENGINE_PRIMITIVE_PARTICLE_MESH_GROUP, 0x88000) { }

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleMesh::CEngineInternalPrimitiveParticleMesh()
    : CEngineInternalPrimitiveBase(ENGINE_PRIMITIVE_PARTICLE_MESH, 0x8000) { }

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerParticleMeshGroup::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type == ENGINE_PRIMITIVE_PARTICLE_MESH_GROUP)
        return new CEngineInternalPrimitiveParticleMeshGroup;
    if (type == ENGINE_PRIMITIVE_PARTICLE_MESH)
        return new CEngineInternalPrimitiveParticleMesh;
    return 0;
}
