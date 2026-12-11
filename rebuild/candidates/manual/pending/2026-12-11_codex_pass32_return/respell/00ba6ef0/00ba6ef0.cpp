// Leaf: ?GetSupportedTypes@CEnginePrimitiveManagerStaticMeshesBase@@UBEXAAVCEnginePrimitiveTypeList@@@Z
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#define FABLE_RETAIL_CENGINEPRIMITIVETYPELIST_ADD
#include "engine/CEnginePrimitiveTypeList.h"

void CEnginePrimitiveManagerStaticMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList& types) const
{
    types.Add(ENGINE_PRIMITIVE_STATIC_MESH);
    types.Add(ENGINE_PRIMITIVE_MORPHED_STATIC_MESH);
    types.Add(ENGINE_PRIMITIVE_STATIC_MESH_FROM_FILE);
}
