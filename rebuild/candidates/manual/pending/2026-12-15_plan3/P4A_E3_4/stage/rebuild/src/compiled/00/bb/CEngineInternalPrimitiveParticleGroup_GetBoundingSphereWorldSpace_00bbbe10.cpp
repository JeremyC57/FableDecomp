// CEngineInternalPrimitiveParticleGroup::GetBoundingSphereWorldSpace(C3DBoundingSphere&): vftable slot 18 of CEngineInternalPrimitiveParticleGroup (retail RTTI); copies BSphere (+0x5C) out and answers true.
// Leaf: ?GetBoundingSphereWorldSpace@CEngineInternalPrimitiveParticleGroup@@UAE_NAAVC3DBoundingSphere@@@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_00bbbe10@@QAEEPAUP_00bbbe10@@@Z) on a local model; now the member declared in
// engine/CEngineInternalPrimitiveParticleGroup.h (_RTTI_SLOTS), with the define prefix of the landed sibling 0x00BBBF00 PrimTypeMatchesGroup.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

bool CEngineInternalPrimitiveParticleGroup::GetBoundingSphereWorldSpace(C3DBoundingSphere& sphere)
{
    sphere = BSphere;
    return true;
}
