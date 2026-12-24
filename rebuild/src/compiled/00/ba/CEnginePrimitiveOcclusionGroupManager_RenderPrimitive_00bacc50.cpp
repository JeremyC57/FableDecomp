// CEnginePrimitiveOcclusionGroupManager::RenderPrimitive -- the first render of a group sets up its occlusion info for the current layer; every render counts the
//   frame and queues a bounding box as sub-primitive
// Leaf: ?RenderPrimitive@CEnginePrimitiveOcclusionGroupManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BACC50, 184 bytes, thiscall, `ret 0Ch`; slot 7 of the class table 0x012A1308.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: operator new 0x00BFEA1A, CEnginePrimitiveOcclusionInfo::CEnginePrimitiveOcclusionInfo 0x00B2FA90, CEngineSubPrimitiveBase::operator new 0x00BEB540,
//   CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, CEngineSubPrimitiveRenderer::AddSubPrimitive 0x00B84720. SetupOcclusionInfo and the constructor of
//   CEngineSubPrimitiveBoundingBox (table 0x012A3E84) stand inline.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_SETUP_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP_MANAGER_FRIEND
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_CLASS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBOUNDINGBOX_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADDTYPED
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "fable_compiler.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/EEngineOcclusionLayer.h"
#include "engine/CEngineInternalPrimitiveOcclusionGroup.h"
#include "engine/CEnginePrimitiveOcclusionGroupManager.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/CEngineSubPrimitiveBoundingBox.h"
#include "engine/CEngineSubPrimitiveRenderer.h"

namespace NEngineInternal {
extern CEnginePrimitiveRendererSharedData* GPPrimitiveRendererSharedData;   // 0x01436E78
extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer;                 // 0x01436E74
}

ERendered CEnginePrimitiveOcclusionGroupManager::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer, CEngineSubPrimitiveChain&)
{
    CEngineInternalPrimitiveOcclusionGroup& group = static_cast<CEngineInternalPrimitiveOcclusionGroup&>(primitive);
    if (group.FramesRendered == 0)
        group.SetupOcclusionInfo(NEngineInternal::GPPrimitiveRendererSharedData->GetCurrentOcclusionLayer());
    ++group.FramesRendered;
    NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(SUBPRIM_TYPE_BOUNDING_VOLUME, new CEngineSubPrimitiveBoundingBox(&group), 0.0f, this);
    return RENDERED_OBJECT;
}
