// 00ba4c10 CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive
// Leaf: ?PreloadPrimitive@CEnginePrimitiveManagerStaticMeshesBase@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z
// Flags: /Gr /d2inlT400
// Inline-budget: the mesh-detail lookup, level selection and mipmap computation all expand in the retail preloader.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_APPROPRIATELOD
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_MESHRENDER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DMESHINFO_LODERROR
#define FABLE_RETAIL_C3DMESH2_PRIMITIVES
#define FABLE_RETAIL_C3DPRIMITIVE2_RENDER
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#define FABLE_RETAIL_CGRAPHICINFO_GETWIDTH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_MESHPRIMITIVE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CEngineInternalPrimitiveMorphedStaticMesh.h"
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CGraphicInfo.h"
#include "engine/GFFloatToLongFloor.h"
#include "fable_assert.h"
#include "engine/CEnginePrimitiveManagerMeshBasePreload.inl"

bool CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive(CEngineInternalPrimitiveBase& primitive_base, const C3DVector& cam_pos, unsigned long flags)
{
    CEngineInternalPrimitiveStaticMesh& primitive = static_cast<CEngineInternalPrimitiveStaticMesh&>(primitive_base);
    const CGraphicDataBank* graphic_bank = primitive.MeshInfo->PeekTextureBank();
    CEngineInternalPrimitiveMorphInfo* morph_info = primitive.GetMorphInfo();
    C3DVector center = primitive.MeshInfo->GetBoundingSphere().GetCenter();
    primitive.ObjectTransform.TransformPoint(center);
    float distance = (center - cam_pos).GetMagnitude();
    const C3DMeshInfo* mesh_info = primitive.MeshInfo;
    if ((flags & 4) && primitive.ShadowMeshInfo) {
        mesh_info = primitive.ShadowMeshInfo;
    }
    float radius = mesh_info->GetBoundingSphere().GetRadius() * primitive.Scale;
    unsigned long lod = GetAppropriateLOD(mesh_info, distance, radius, CEnginePrimitiveRenderUtil::GetLODErrorTolerance());
    CCountedPointer<const C3DMesh2> mesh;
    if (mesh_info->GetMesh(mesh, lod, 0)) {
        bool failed = false;
        if ((flags & 1) && lod < mesh_info->GetBestCurrentDetailLevel()) failed = true;
        unsigned long no_primitives = mesh->GetPrimitiveCount();
        for (unsigned long c_prim = 0; c_prim < no_primitives; ++c_prim) {
            C3DPrimitive2* mesh_prim = mesh->GetPrimitive(c_prim);
            for (unsigned long c_block = 0; c_block < mesh_prim->GetStaticBlockCount(); ++c_block) {
                long material_index = mesh_prim->GetStaticBlock(c_block)->GetMaterialIndex();
                const C3DMeshMaterial* material = mesh->GetMaterial(material_index);
                if (material->IsDegenerateTriangles()) continue;
                if (!material->GetDiffuseMapBankIndex()) continue;
                unsigned long mipmap = GetAppropriateMipmap(cam_pos, primitive.ObjectTransform, *mesh_prim, primitive.Scale, material, graphic_bank);
                if (material->GetDiffuseMapBankIndex())
                    PreloadDiffuseTexture(material, morph_info, mipmap, failed, graphic_bank);
                if (material->GetBumpMapBankIndex())
                    PreloadBumpTexture(material, morph_info, mipmap, failed, graphic_bank);
                if (material->GetReflectionMapBankIndex())
                    PreloadReflectionTexture(material, mipmap, failed, graphic_bank);
            }
        }
        return failed;
    }
    return true;
}
