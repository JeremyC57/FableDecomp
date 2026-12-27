// CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc() -- the description of the repeated mesh for the primitive renderer
// Leaf: ?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF9BC0, 254 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: none.
// Source: engine_local_detail_primitives.cpp 131-146 (FableWin.pdb).
// Inline-budget: /d2inlS127 is the smallest N that is equal: 126 gives 128 bytes, 127 gives 254 (/d2inlT needs 132).
//   The constructor of CAddMeshDesc (engine_primitive_manager_repeated_meshes.hpp 51) is expanded in Fable.exe at the return, up to the last store at 0x00BF9C8D; at the default limit VC7.1 calls it.
// Flags: /d2inlS127
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_WIND
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"

using NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc;

CAddMeshDesc CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc()
{
    CEngineFadeDistance fade(Type->PeekFadeStartBeforeVideoOptionModifier(), Type->PeekFadeEndBeforeVideoOptionModifier());
    unsigned long flags = 0x100;
    if (Type->HasLandscapeNormalLighting())
        flags |= 0x8000;
    return CAddMeshDesc(Type->PeekMesh(), ObjectCount, ObjectMatricies, ObjectOffsets, LandscapeNormalArray, SubSections, WindDelayArray, Type->PeekWindSkewRandomFactor(),
                        BoundingBox, BoundingSphere, MaxObjectScale, fade, flags, Type->PeekAlphaRef(), Type->PeekAlphaMipBias(), true, 1);
}
