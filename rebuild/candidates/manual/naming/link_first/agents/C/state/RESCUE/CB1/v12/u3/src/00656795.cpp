// Leaf: ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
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
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElement::CQuestInfoElement(float scale)
    : ID(0), ScriptID(0), Scale(scale)
{
}
}
