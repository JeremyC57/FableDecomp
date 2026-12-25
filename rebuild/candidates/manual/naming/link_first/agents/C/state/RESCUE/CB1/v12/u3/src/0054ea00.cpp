// Leaf: ??0CViewport@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CViewport.h"
namespace NUISystem {
CViewport::CViewport(long def)
    : CChangingStateComponent(def)
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
