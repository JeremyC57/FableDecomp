// Leaf: ??0CSprite@NUISystem@@QAE@ABV01@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
CSprite::CSprite(const CSprite& other)
    : CChangingStateComponent(other)
    , NoRenderNextFrame(0)
    , Sprite2DFlag(static_cast<EEngineSprite2DFlag>(2))
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
