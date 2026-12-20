// C3DQuadricBasedMeshOptimiser::BeginOptimisation builds the mesh and applies its initial collapse costs.
// Leaf: ?BeginOptimisation@C3DQuadricBasedMeshOptimiser@@QAE?AV?$CCountedPointer@VC3DOptimisedMeshBase@@@@AAVC3DMeshFile@@M@Z
// Link-first group 2 (B3): the local is CCountedPointer<COptimisedMesh> (FableWin.pdb names the converting ctor to CCountedPointer<C3DOptimisedMeshBase>
//   used by the return), so the Reset call spells the PDB Reset<COptimisedMesh> of row 0x00AA4460; DELETEDATA_DECL_ONLY: DeleteData has a strong home 0x00AA4310.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_QUADRIC_BEGIN_OPTIMISATION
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
#include "engine/C3DQuadricBasedMeshOptimiser.h"

CCountedPointer<C3DOptimisedMeshBase>
C3DQuadricBasedMeshOptimiser::BeginOptimisation(C3DMeshFile& file, float quality)
{
    using namespace QuadricOptimiserInternals;
    COptimisationParameters params;
    params.Scaling = quality;
    params.EdgeWeight = 1000.0f;
    params.EdgeCost = 1000000.0f;
    params.GroupWeight = 2.5f;
    params.TextureWeight = 0.00075f;
    params.TexturePenalty = 1000000.0f;
    params.UnsplitTextureWeight = 25000.0f;
    params.UnsplitNormalWeight = 50.0f;
    params.HighPenalty = 1000000.0f;
    params.MaximumBonesPerVertex = 3;
    CCountedPointer<COptimisedMesh> mesh;
    mesh.Reset(new COptimisedMesh(file));
    mesh->Initialise(params);
    return mesh;
}
