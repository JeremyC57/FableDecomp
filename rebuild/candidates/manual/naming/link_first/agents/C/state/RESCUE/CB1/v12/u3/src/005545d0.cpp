// Leaf: ??0CMorphingSprite@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/NUISystem_CMorphingSprite.h"
namespace NUISystem {
CMorphingSprite::CMorphingSprite(long def)
    : CSprite(def)
    , RenderCount(0)
{
    GetDataFromDef();
}
}
