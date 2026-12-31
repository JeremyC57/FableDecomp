// Leaf: ?GetUsedBones@C3DMesh2@@ABEXAAV?$CArray@_N@@@Z
// Retail 0x00A8B5F0, 194 bytes. Primitive GetUsedBones 0x00A8FCF0.
// C3DMesh2::GetUsedBones(CArray<bool>& used) const: marks the root bone and the bones of the primitives, helper points and dummy objects.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHSTATS_PROTECTED_POOL
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_INITIALISEBONES
#define FABLE_RETAIL_C3DPRIMITIVE2_GETUSEDBONES_ONE
#include "engine/C3DMesh2.h"

void C3DMesh2::GetUsedBones(CArray<bool>& used) const
{
    if (used.size() > 0)
        used[0] = true;
    for (unsigned long i = 0; i < PrimitiveCount; ++i)
        Primitives[i].GetUsedBones(used);
    for (const std::pair<unsigned long, C3DHelperPoint>* i = HelperPoints.begin(); i != HelperPoints.end(); ++i) {
        const C3DHelperPoint& helper = i->second;
        if (helper.BoneIndex != -1)
            used.At(helper.BoneIndex) = true;
    }
    for (const std::pair<unsigned long, C3DDummyObject>* i = DummyObjects.begin(); i != DummyObjects.end(); ++i) {
        const C3DDummyObject& dummy = i->second;
        if (dummy.GetBoneIndex() != -1)
            used.At(dummy.GetBoneIndex()) = true;
    }
}
