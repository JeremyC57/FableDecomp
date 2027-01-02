#include "fable_compiler.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CTEXTURE
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicInfo.h"

namespace NUISystem {
// 0x0041AB00, landed: an ordinary function of the same original file, expanded here.
inline unsigned long CSprite::GetDefaultGraphicIndex()
{
    return LoadAndReturnDef()->States[0].GraphicIndex;
}

void CSprite::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    Angle = def->Angle;
    Width = (unsigned long)def->Width;
    Height = (unsigned long)def->Height;
    Sprite2DFlag = (EEngineSprite2DFlag)def->Sprite2DFlag;
    if (def->States.size())
        GraphicIndex = GetDefaultGraphicIndex();
    else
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
