// Leaf: ?BuildBoneInfoTree@C3DAnimationBuilder@@AAE?AV?$CCountedPointer@VCBoneInfo@C3DAnimationBuilder@@@@ABVC3DMesh2@@AAV?$CArray@V?$CCountedPointer@VCBoneInfo@C3DAnimationBuilder@@@@@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the overflow member calls the original nontrivial range copy and fill helpers out of line. Both helpers and the 218-byte overflow copy are independently graded.
// FableWin 034872A0 identifies the mesh overload. Its landed caller uses this shared body.
#define FABLE_RETAIL_C3DANIMATIONBUILDER_BASE
#define FABLE_RETAIL_C3DBONE2_PEEK
#define FABLE_RETAIL_C3DMESH2_BONES
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_ANIMATION_BUILDER_LONG_DISTANCE_PASS30
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DONOR_PASS26
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CARRAY_INDEX_ASSERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_POSTMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DETERMINANT
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/C3DAnimationBuilder.h"

#define FABLE_RETAIL_MESH_ANIMATION_TREE_PASS30
#include "engine/C3DBone2.h"
#include "engine/C3DMesh2.h"
#include "fable_assert.h"
// Inline-budget: the overflow member calls the original nontrivial range copy and fill helpers out of line. Both helpers and the 218-byte overflow copy are independently graded.
// FableWin 034872A0 names the mesh overload and its three CArray::push_back sites.
CCountedPointer<C3DAnimationBuilder::CBoneInfo> C3DAnimationBuilder::BuildBoneInfoTree(
    const C3DMesh2& mesh, CArray<CCountedPointer<CBoneInfo> >& bone_list)
{
    CArray<CCountedPointer<CBoneInfo> > root_bones;
    bone_list.clear();
    for (unsigned long c_bone = 0; c_bone < mesh.GetBoneCount(); ++c_bone) {
        CCountedPointer<CBoneInfo> bone_info(new CBoneInfo);
        const C3DBone2& bone = *mesh.GetBone(c_bone);
        bone_info->Name = mesh.GetBoneName(c_bone);
        bone_info->Index = c_bone;
        bone_info->OriginalNoChildren = bone.GetOriginalNoChildren();
        long parent_index = bone.GetParent();
        if (parent_index >= 0) {
            FABLE_RETAIL_ASSERT(parent_index < bone_list.size());
            CBoneInfo& parent = *bone_list[parent_index];
            parent.Children.push_back(bone_info);
        } else {
            root_bones.push_back(bone_info);
        }
        bone_list.push_back(bone_info);
    }
    if (root_bones.size() == 0)
        return 0;
    return root_bones[0];
}
