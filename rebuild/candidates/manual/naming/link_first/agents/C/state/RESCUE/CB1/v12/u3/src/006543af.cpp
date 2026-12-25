// Leaf: ??0CMultiStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace NPlayerGui {
CMultiStatBar::CMultiStatBar(const CPlayerGuiDef& def)
    : CStatBar(def), CurrentType(STAT_UPDATE_COUNT), CurrentColour(0, 0, 0, 255), CurrentGraphic(0), CurrentEffect(0),
      CurrentTimeLeft(0.0f), WaitingTimeLeft(0.0f)
{
}
}
