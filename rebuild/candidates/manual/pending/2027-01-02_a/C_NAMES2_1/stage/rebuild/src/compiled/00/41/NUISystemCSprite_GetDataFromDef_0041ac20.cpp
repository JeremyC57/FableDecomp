// NUISystem::CSprite::GetDataFromDef() -- read the definition of the sprite: angle, width, height, sprite flag and the graphic of its first state; with a graphic, take its size from
//   the bank of the front end, start its first frame loading, and fetch that frame once (forced) and let it go
// Leaf: ?GetDataFromDef@CSprite@NUISystem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041AC20, 881 bytes, `ret` (called from the constructor of CSprite 0x0041B800).
// Callees: slot 108 LoadAndReturnDef (hidden pointer) and the Delete of the definition on its last reference, __ftol2, CManager::GetInstance 0x0041E5F2, bank slots 21 and 22
//   (GetGraphicFrameWidth, GetGraphicFrameHeight), CGraphicInfoFrame::BeginLoading 0x009FE620, and those of the expanded CGraphicInfoFrame::GetFrame 0x0041C260: CResource::ListRemove
//   0x009FBFB0 and ListInsert 0x009FBF90, CFrameData::BeginLoading 0x009FDE80, the constructor of CFrameData 0x009FE380, InternalGetFrameForcedLoading 0x009FF6B0,
//   CGraphicFrameData::Uninitialise 0x009FCBA0, operator new and delete.
// Classes: engine headers only (CSprite, CUIDef, CUIStateDef, CManager, CGraphicInfo, CGraphicFrame).
#include "fable_compiler.h"
#define FABLE_RETAIL_CGRAPHICDATABANK_POINTER_DTOR_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicInfo.h"

namespace NUISystem {
void CSprite::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    Angle = def->Angle;
    Width = (unsigned long)def->Width;
    Height = (unsigned long)def->Height;
    Sprite2DFlag = (EEngineSprite2DFlag)def->Sprite2DFlag;
    if (def->States.size()) {
        unsigned long graphic = LoadAndReturnDef()->States[0].GraphicIndex;
        GraphicIndex = graphic;
    } else
        GraphicIndex = 0;
    if (GraphicIndex > 0) {
        Size.X = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameWidth(GraphicIndex, 0);
        Size.Y = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameHeight(GraphicIndex, 0);
        const CGraphicInfoFrame* info_frame = CManager::GetInstance()->GetGraphicsBank()->PeekGraphicInfoFrame(GraphicIndex, 0);
        info_frame->BeginLoading(0, 0x10);
        CGraphicFrame frame;
        info_frame->GetFrame(frame, 0, 1);
    }
}
}
