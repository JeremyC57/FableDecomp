// Leaf: ??0CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@ABVCWideString@@_NM@Z
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementTick::CQuestInfoElementTick(const CWideString& text, bool ticked, float scale)
    : CQuestInfoElement(scale), Graphic(0), Text(text), Ticked(ticked)
{
}
}
