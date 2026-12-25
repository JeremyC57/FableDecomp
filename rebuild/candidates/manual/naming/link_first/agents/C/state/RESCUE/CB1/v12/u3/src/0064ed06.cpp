// Leaf: ??0CDrawPerceivers@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
#pragma optimize("y", off)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawPerceivers::CDrawPerceivers(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList),
      State((EPerceivedState)0), Allegiance((EPerceivedAllegiance)0), FrameInterp(0.0f), ThrobScale(1.0f), ThingCount(0)
{
    PrimitiveHandles.resize(3);
}
}
