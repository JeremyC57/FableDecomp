// Leaf: ??0COptimisedMesh@QuadricOptimiserInternals@@QAE@AAVC3DMeshFile@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEBONECHUNK_GETBONE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
#include "engine/CArray.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileBoneChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/COptimisedMesh.h"

namespace QuadricOptimiserInternals {
COptimisedMesh::COptimisedMesh(C3DMeshFile& mesh)
{
    C3DMeshFileRootChunk& root = *mesh.GetRoot();
    CCountedPointer<C3DMeshFileSubMeshChunk> src_submesh = root.FindFirstSubMesh();
    while (src_submesh.Get()) {
        COptimisedSubMesh opt_submesh;
        CCountedPointer<C3DMeshFilePrimitiveChunk> src_prim = src_submesh->FindFirstPrimitive();
        while (src_prim.Get()) {
            CCountedPointer<COptimisedPrimitive> opt_prim = new COptimisedPrimitive(*src_prim);
            opt_submesh.Primitives.push_back(opt_prim);
            src_prim = src_submesh->FindNextPrimitive(src_prim);
        }
        CCountedPointer<C3DMeshFileBoneChunk> src_bone = src_submesh->FindFirstBone();
        while (src_bone.Get()) {
            opt_submesh.Bones.push_back(COptimisedBone(src_bone->GetName(),src_bone->GetParentIndex()));
            src_bone = src_submesh->FindNextBone(src_bone);
        }
        SubMeshes.push_back(opt_submesh);
        src_submesh = root.FindNextSubMesh(src_submesh);
    }
}
}
