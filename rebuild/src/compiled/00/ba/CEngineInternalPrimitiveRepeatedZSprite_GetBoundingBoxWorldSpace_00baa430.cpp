// CEngineInternalPrimitiveRepeatedZSprite::GetBoundingBoxWorldSpace(C3DBoundingBox&): vftable slot of CEngineInternalPrimitiveRepeatedZSprite (retail RTTI);
// copies BoundingBox (+0x74) out and answers true.
// Leaf: ?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveRepeatedZSprite@@UAE_NAAVC3DBoundingBox@@@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_00baa430@@QAEEPAUP_00baa430@@@Z) on a local model; now the override declared in
// engine/CEngineInternalPrimitiveRepeatedZSprite.h behind FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_BOUNDS (prefix of the landed 0x00BAA4E0).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_BOUNDS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"

bool CEngineInternalPrimitiveRepeatedZSprite::GetBoundingBoxWorldSpace(C3DBoundingBox& box)
{
    box = BoundingBox;
    return true;
}
