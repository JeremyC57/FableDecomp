// 00bd2360 CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive
// Leaf: ?PreloadPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z
// Flags: /Gr /d2inlT400
// Inline-budget: the mesh-detail lookup, level selection and mipmap computation all expand in the retail preloader.
// Pick-any: ?GetMagnitude@C3DVector@@QBEMXZ (33 B, retail 0x00C25970; emitted, not called by the leaf) is the X_THEN_YZ body: NEQ retail,
//   object-identical (bytes, relocation symbols, selection) to the copies the landed 0x008E5D40, 0x00986210 and 0x0082FD90 emit. Every
//   copy-EQ body (default, SQUARED_LOCAL, NAMED_SQUARED, SQRTF) gives DIFFER(1161v1159) here (2026-12-08; park50 RESULTS row 26).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_ANIMATED_MESH_PRELOAD_PASS30
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ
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
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CGraphicInfo.h"
#include "engine/GFFloatToLongFloor.h"
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_ANIMATED_MESH_PRELOAD_PASS30
#include "engine/CEngine.h"
#include "fable_assert.h"
#include "engine/CEnginePrimitiveManagerMeshBasePreload.inl"


bool CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive(
    CEngineInternalPrimitiveBase& primitive_base, const C3DVector& cam_pos, unsigned long flags)
{
    CEngineInternalPrimitiveAnimatedMesh& primitive = static_cast<CEngineInternalPrimitiveAnimatedMesh&>(primitive_base);
    CMatrix3x4 obj_transform;
    primitive.CalcInterpolatedObjectTransform(obj_transform, 1.0f, true);
    C3DVector center = primitive.MeshInfo->GetBoundingSphere().GetCenter();
    obj_transform.TransformPoint(center);
    float distance = (center - cam_pos).GetMagnitude();
    float radius = primitive.MeshInfo->GetBoundingSphere().GetRadius() * primitive.Scale;
    unsigned long lod = GetAppropriateLOD(primitive.MeshInfo, distance, radius,
                                           CEnginePrimitiveRenderUtil::GetCharacterLODErrorTolerance());
    CCountedPointer<const C3DMesh2> mesh;
    unsigned long get_flags = 0;
    if (lod + 1 < primitive.MeshInfo->GetBestCurrentDetailLevel()) {
        get_flags |= 0x20;
        if ((flags & 2) && distance < NEngineInternal::GPEngine->GetActorRadius())
            NEngineInternal::GPEngine->SetActorsLoading();
    }
    if (primitive.MeshInfo->GetMesh(mesh, lod, get_flags)) {
        bool failed = false;
        if (flags & 1) {
            if (lod < primitive.MeshInfo->GetBestCurrentDetailLevel())
                failed = true;
        }
        unsigned long no_primitives = mesh->GetPrimitiveCount();
        for (unsigned long c_prim = 0; c_prim < no_primitives; ++c_prim) {
            C3DPrimitive2* mesh_prim = mesh->GetPrimitive(c_prim);
            const C3DMeshMaterial* material = mesh->GetMaterial(mesh_prim->GetMaterialIndex());
            const CGraphicDataBank* graphic_bank = primitive.MeshInfo->PeekTextureBank();
            CMatrix3x4 obj_transform;
            primitive.CalcInterpolatedObjectTransform(obj_transform, 1.0f, true);
            unsigned long mipmap = GetAppropriateMipmap(cam_pos, obj_transform, *mesh_prim, primitive.Scale, material, graphic_bank);
            CEngineInternalPrimitiveMorphInfo* morph_info = primitive.GetMorphInfo();
            if (material->GetDiffuseMapBankIndex())
                PreloadDiffuseTexture(material, morph_info, mipmap, failed, graphic_bank);
            if (material->GetBumpMapBankIndex())
                PreloadBumpTexture(material, morph_info, mipmap, failed, graphic_bank);
            if (material->GetReflectionMapBankIndex())
                PreloadReflectionTexture(material, mipmap, failed, graphic_bank);
        }
        return failed;
    }
    return true;
}