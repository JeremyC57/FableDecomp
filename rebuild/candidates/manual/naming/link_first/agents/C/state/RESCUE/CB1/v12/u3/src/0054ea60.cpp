// Leaf: ??0CViewport@NUISystem@@QAE@ABV01@@Z
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CViewport.h"
namespace NUISystem {
CViewport::CViewport(const CViewport& other)
    : CChangingStateComponent(other)
    , GraphicIndex(0)
{
    GetDataFromDef();
}
}
