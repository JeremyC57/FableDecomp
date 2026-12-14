// Leaf: ?Render2DPrimitive@CEnginePrimitiveManagerText@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_RENDER2D_PASS32
#define FABLE_RETAIL_PROJECT_TEXT_PASS27
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PORTABLE_NEW_PASS23
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADDTYPED
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_SETTERS_ALPHAFLOAT
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTODISTANCE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTOZ
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_CLOTH2D
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_ALPHAMASK
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#include "engine/CEngineRenderEnums.h"
#include "engine/CEngineInternalPrimitiveText.h"
#include "engine/CEnginePrimitiveManagerText.h"
#include "engine/CEngineSubPrimitiveRenderer.h"
#include "engine/CEngineSubPrimitiveText.h"
#include "engine/CEnginePrimitiveRenderer2D.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
#include "engine/CEnginePrimitive2DViewportManager.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"

namespace NEngineInternal {
    extern CEnginePrimitiveRenderer2D* GPPrimitiveRenderer2D;
    extern CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo;
    extern CEngineResourceManager* GPResourceManager;
    extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer;
}

inline const C2DAlphaMaskInfo* CEnginePrimitiveRenderUtil::GetCurrent2DAlphaMaskInfo()
{
    CEnginePrimitive2DViewportManager* manager = GFDebugPDynamicCast(
        NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(ENGINE_PRIMITIVE_2D_VIEWPORT),
        (CEnginePrimitive2DViewportManager*)0);
    return manager->GetCurrentAlphaMask();
}

void CEnginePrimitiveManagerText::Render2DPrimitive(CEngineInternalPrimitiveBase& primitive_base,
    CEngineSubPrimitiveChain& subprim_chain, ESubPrimitiveType subprim_type)
{
    CEngineInternalPrimitive2DText& primitive = static_cast<CEngineInternalPrimitive2DText&>(primitive_base);
    if (!primitive.Colour.A || !NEngineInternal::GPPrimitiveRenderer2D->GetEnable2DLayer(primitive.Layer))
        return;

    CEngineSubPrimitiveText* subprim = new CEngineSubPrimitiveText(&primitive);
    subprim->Pos.X = primitive.Pos.X;
    subprim->Pos.Y = primitive.Pos.Y;
    subprim->Pos.Z = 0;
    subprim->Scale = primitive.Scale;
    subprim->Colour = primitive.Colour;
    subprim->Text = primitive.Text;
    subprim->Font = primitive.Font;
    const C2DAlphaMaskInfo* alpha_mask_info = GetCurrent2DAlphaMaskInfo();
    if (alpha_mask_info->AlphaMaskBankIndex && alpha_mask_info->AlphaMaskBank) {
        CGraphicFrame graphic_frame;
        if (NEngineInternal::GPResourceManager->PeekGraphicBank((EGraphicBankNo)0)
            ->PeekGraphicInfoFrame(alpha_mask_info->AlphaMaskBankIndex, 0)->GetFrame(graphic_frame, 0, 1))
            subprim->Mask = graphic_frame.GetTexture();
        else
            subprim->Mask = 0;
    } else {
        subprim->Mask = 0;
    }

    subprim->SetAlpha(subprim->Colour.A);
    subprim->SetRenderFlags(1);
    float z = NEngineInternal::GPPrimitiveRenderer2D->Layer2DToSortDistance(primitive.Layer);
    NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(subprim_type, subprim, z, this);
}
