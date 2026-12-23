// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// CEnginePrimitiveManager2DParticleGroup::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocates and constructs a 2D particle group primitive (0x108 bytes); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE1A00, length 121 bytes (128 with padding).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 (called with (0x20, 0x80000000)), malloc @ 0x00BFEA0E (the two list sentinels). Vtables (rtti-vtables.tsv):
// 0x012A59D4 = CEngineInternalPrimitiveParticleGroup, 0x012A7E3C = CEngineInternalPrimitive2DParticleGroup.
// Shape: `type` is not tested (`ret 4`, `this` unused). The group constructor runs the base constructor, stores the group
// vtable, then builds its members as the landed group destructor @ 0x00BBA140 lays them out: the 4-byte STLport list
// Primitives at +0x48 (sentinel cleared, 0x10-byte node malloc'd and self-linked, then published), the three-pointer CArray
// PrimitiveIDToIterator at +0x4C, the 4-byte list FreePrimitiveIDs at +0x58 (0xC-byte node); the two malloc argument pops
// merge into one `add esp,8`. The 2D group then zeroes its four words +0x5C..+0x68 and stores its own vtable last. One zero
// register (edi) serves the null test and every clear. All three constructors (2D group, group, list) must be
// `__forceinline`: VC7.1 keeps a constructor of this size out of line otherwise.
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
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DPARTICLEGROUP
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_CTOR
#include "engine/CEngineInternalPrimitive2DParticleGroup.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveManagerParticleGroup.h"
namespace std {
template<> _List_base<long, allocator<long> >::~_List_base();     // 0x0042AB73
}

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup::CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType type, unsigned long flags)
    : CEngineInternalPrimitiveBase(type, flags) { }

FABLE_FORCEINLINE CEngineInternalPrimitive2DParticleGroup::CEngineInternalPrimitive2DParticleGroup()
    : CEngineInternalPrimitiveParticleGroup(ENGINE_PRIMITIVE_2D_PARTICLE_GROUP, 0x80000000) { }

class CEnginePrimitiveManager2DParticleGroup : public CEnginePrimitiveManagerParticleGroup  { public:
    CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManager2DParticleGroup::CreateInternalPrimitive(EEnginePrimitiveType)
{
    return new CEngineInternalPrimitive2DParticleGroup;
}
