// CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(handle, desc) -- the description goes into the primitive of the handle; the mesh and its textures start to load
// Leaf: ?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B991D0, 295 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: C3DMeshInfo::BeginLoading 0x00A256F0, C3DMeshInfo::BeginLoadingTextures 0x00A23C50. Global: NEngineInternal::GPPrimitiveRenderer 0x01436E80.
// Source: engine_primitive_manager_repeated_meshes.cpp 190-214 (FableWin.pdb).
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_CONST_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_BEGINLOADINGTEXTURES
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CEngineRenderEnums.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/NEnginePrimitiveManagerRepeatedStaticMeshes_CAddMeshDesc.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

void CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle& handle, const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    CEngineInternalPrimitiveRepeatedStaticMesh& primitive = (CEngineInternalPrimitiveRepeatedStaticMesh&)handle.GetData();
    primitive.MeshInfo = desc.MeshInfo;
    primitive.VectorNormals = desc.VectorNormals;
    primitive.ObjectCount = desc.ObjectCount;
    primitive.EnginePrimitiveFlags = desc.EnginePrimitiveFlags;
    primitive.Alpha = 0xff;
    primitive.AlphaRef = (unsigned char)desc.AlphaRef;
    primitive.AlphaMipBias = desc.AlphaMipBias;
    primitive.SubSections = desc.SubSections;
    primitive.BoundingBox = desc.BoundingBox;
    primitive.BoundingSphere = desc.BoundingSphere;
    primitive.MaxScale = desc.MaxScale;
    primitive.WindDelayArray = desc.WindDelayArray;
    primitive.WindScaleFactor = desc.WindScaleFactor;
    primitive.ObjectMatricies = desc.ObjectMatricies;
    primitive.ObjectOffsets = desc.ObjectOffsets;
    primitive.AlphaTransformOffset = desc.FadeDist.FadeBeginDistance / (desc.FadeDist.MaxDrawDistance - desc.FadeDist.FadeBeginDistance) + 1.0f;
    primitive.AlphaTransformMult = 1.0f / (desc.FadeDist.FadeBeginDistance - desc.FadeDist.MaxDrawDistance);
    float alpha = (float)desc.AlphaRef * (1.0f / 255.0f);
    primitive.FadeDistance.MaxDrawDistance = (1.0f - alpha) * desc.FadeDist.MaxDrawDistance + alpha * desc.FadeDist.FadeBeginDistance;
    primitive.FadeDistance.FadeBeginDistance = desc.FadeDist.FadeBeginDistance;
    const C3DMeshInfo* mesh_info = primitive.MeshInfo;
    if (!NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad()) {
        mesh_info->BeginLoading(0, false, false);
        mesh_info->BeginLoadingTextures(BANK_LOAD_PRIORITY_NORMAL);
    }
}
