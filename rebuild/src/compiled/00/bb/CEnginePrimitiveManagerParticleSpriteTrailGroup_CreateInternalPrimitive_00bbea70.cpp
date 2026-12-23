// CEnginePrimitiveManagerParticleSpriteTrailGroup::CreateInternalPrimitive(long) -- allocate and construct a particle sprite-trail group primitive (0xbc bytes: the particle-group part with base type 0x1d and flags 0x88000, then the derived vtable); null when the allocation fails
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerParticleSpriteTrailGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBEA70, length 121 bytes (+ int3 padding).
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @
// 0x00B8FF00 (0x1d, 0x88000), malloc @ 0x00BFEA0E (each list's sentinel node). Vtables 0x012A59D4 =
// CEngineInternalPrimitiveParticleGroup and 0x012A5BFC = CEngineInternalPrimitiveParticleSpriteTrailGroup
// (rtti-vtables.tsv). The type argument is unused (`ret 4`).
// Layout: the retail particle group (see 0x00BBCEB0: lists at +0x48 / +0x58, id array +0x4c, sphere +0x5c, 0xac
// bytes) plus the trail group's own 0x10 bytes, which this constructor leaves alone.
// Shape: the inlined (`__forceinline`) particle-group constructor exactly as in 0x00BBCEB0 with the trail group's
// type and flags, then the derived class's inline constructor stores its own vtable last (after `pop edi`).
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
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLESPRITETRAILGROUP_VIRTUAL_MODEL
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLESPRITETRAILGROUP_CLASS
#include "engine/CEngineInternalPrimitiveParticleSpriteTrailGroup.h"
#include "engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h"
namespace std {
template<> _List_base<long, allocator<long> >::~_List_base();     // 0x0042AB73
}

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup::CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType type, unsigned long flags)
    : CEngineInternalPrimitiveBase(type, flags) { }

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleSpriteTrailGroup::CEngineInternalPrimitiveParticleSpriteTrailGroup()
    : CEngineInternalPrimitiveParticleGroup(ENGINE_PRIMITIVE_PARTICLE_SPRITE_TRAIL_GROUP, 0x88000) { }

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerParticleSpriteTrailGroup::CreateInternalPrimitive(EEnginePrimitiveType)
{
    return new CEngineInternalPrimitiveParticleSpriteTrailGroup;
}
