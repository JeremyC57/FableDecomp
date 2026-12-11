// Leaf: ?Draw@CViewport@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z
#define FABLE_RETAIL_VIEWPORT_DRAW_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CGraphicDataBank;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CCountedPointer<CGraphicDataBank>::~CCountedPointer() { ReleaseData(); }
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#include "engine/CIEngine.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitive2DViewport.h"

namespace NUISystem {
void CViewport::Draw(CIEngine& engine, CEnginePrimitiveHandle* p_handle, long layer,
                     long* pprimitive_index, CComponent* pparent)
{
    C2DVector position = RelativeRenderPosition;
    C2DExtentsF range(RelativeRenderZoom.X * Size.X, RelativeRenderZoom.Y * Size.Y);
    C2DBoxF clip_box(C2DVector(0,0), C2DVector(CUIScreenUnitConverter::GetBackBufferWidth(),
                                               CUIScreenUnitConverter::GetBackBufferHeight()));
    CRGBColour colour(RenderColour);
    C2DBoxF alpha_clip_box(position, range);
    bool is_independent = IsIndependent();
    bool is_layerindependent = IsLayerIndependent();
    EEngine2DLayer render_layer;
    if (!is_independent && !is_layerindependent)
        render_layer = CManager::GetInstance()->GetLayer(Layer + layer);
    else
        render_layer = CManager::GetInstance()->GetLayer(Layer);
    CEnginePrimitive2DViewport primitive(0,render_layer,clip_box,.125f,false,0.f,
        CManager::GetInstance()->GetGraphicsBank().Get(), GraphicIndex,alpha_clip_box,false,true,
        ENGINE_INTERPOLATION_SET_DEFAULT);
    if (p_handle)
        engine.SetChildPrimitive(*p_handle,(*pprimitive_index)++,primitive,0x40);
    else
        engine.SetPersistentPrimitive(Handle,primitive,0x40);
    long primitive_index=0;
    for (unsigned long count=0; count<Children.size(); ++count)
        Children[count]->Draw(engine,&Handle,0,&primitive_index,0);
    for (unsigned long count=0; count<FakeChildren.size(); ++count)
        if (FakeChildren[count]->IsDrawFromViewport())
            FakeChildren[count]->Draw(engine,&Handle,0,&primitive_index,0);
}
}
