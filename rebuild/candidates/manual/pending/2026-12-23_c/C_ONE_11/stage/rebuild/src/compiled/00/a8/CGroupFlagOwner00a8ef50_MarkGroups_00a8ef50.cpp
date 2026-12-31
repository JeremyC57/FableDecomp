// CGroupFlagOwner_00a8ef50::MarkGroups(const long* index) -- for every 8-byte pair of the vector at +0x1c (its first word an owner), when the owner's own vector (+4..+8, 8-byte elements) is not empty set the byte at `index` of the owner's flag array (+0) to 1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8EF50, length 80 bytes.
// Leaf: ?GetUsedBones@CDeviceIndependent@N3DPrimitive@@ABEXAAV?$CArray@_N@@@Z
// The chunk label (CMeshDataBank::FreeDeviceSpecificResources) is propagated; named by address. Shape: `this` stays in ecx, the index pointer in esi re-read each time, the `size() != 0` test as `test edi,0FFFFFFF8h`, `ret 4`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DPRIMITIVE2_GETUSEDBONES_ONE
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DGROUP2_ADDVERTEXBLEND
#include "engine/EVertexType.h"
#include "engine/C3DPrimitive2.h"
#include "engine/C3DGroup2.h"

void N3DPrimitive::CDeviceIndependent::GetUsedBones(CArray<bool>& used) const
{
    for (unsigned long i = 0; i < GetGroupCount(); ++i) {
        const C3DGroup2& group = PeekGroup(i);
        if (group.GetVertexBlendCount())
            used[group.GetBoneIndex()] = true;
    }
}
