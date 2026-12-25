// Leaf: ??0CSprite@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
CSprite::CSprite(long def)
    : CChangingStateComponent(def)
    , NoRenderNextFrame(0)
    , Sprite2DFlag(static_cast<EEngineSprite2DFlag>(2))
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
