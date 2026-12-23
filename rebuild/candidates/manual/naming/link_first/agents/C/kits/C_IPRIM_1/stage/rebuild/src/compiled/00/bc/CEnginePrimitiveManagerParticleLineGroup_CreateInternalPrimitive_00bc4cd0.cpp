// CEnginePrimitiveManagerParticleLineGroup::CreateInternalPrimitive(type) -- allocate either the particle group or its individual primitive.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerParticleLineGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Identity: proven; own manager RTTI virtualslot1 and original PDB exact CreateInternalPrimitive(EEnginePrimitiveType) API; own created RTTI CEngineInternalPrimitiveParticleLineGroup / CEngineInternalPrimitiveParticleLine with original CIVCountedPointeeBase/CEnginePersistentPrimitiveBase/InternalPrimitiveBase/ParticleGroup chains; group/small IDs26/21 and flags0x88000/0x188000, actual allocation sizes188/104; external original CEngineInternalPrimitiveBase(long,ulong)00B8FF00 exact PDB JK (not enum prototype). Group header/list/vector/named sphere/default ctor store evidence and original typed members.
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
#define FABLE_RETAIL_PASS22_PARTICLE_LINE_RENDER
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLELINEGROUP_CLASS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/_quarantine/CEngineInternalPrimitiveParticleLineGroup.h"
#include "engine/_quarantine/CEngineInternalPrimitiveParticleLine.h"
#include "engine/CEnginePrimitiveManagerParticleLineGroup.h"
namespace std {
template<> _List_base<long, allocator<long> >::~_List_base();     // 0x0042AB73
}

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup::CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType type, unsigned long flags)
    : CEngineInternalPrimitiveBase(type, flags) { }

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleLineGroup::CEngineInternalPrimitiveParticleLineGroup()
    : CEngineInternalPrimitiveParticleGroup(ENGINE_PRIMITIVE_PARTICLE_LINE_GROUP, 0x88000) { }

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleLine::CEngineInternalPrimitiveParticleLine()
    : CEngineInternalPrimitiveBase(ENGINE_PRIMITIVE_PARTICLE_LINE, 0x188000) { }

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerParticleLineGroup::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type == ENGINE_PRIMITIVE_PARTICLE_LINE_GROUP)
        return new CEngineInternalPrimitiveParticleLineGroup;
    if (type == ENGINE_PRIMITIVE_PARTICLE_LINE)
        return new CEngineInternalPrimitiveParticleLine;
    return 0;
}
