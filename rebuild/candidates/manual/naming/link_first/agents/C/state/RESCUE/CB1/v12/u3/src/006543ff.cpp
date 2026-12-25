// Leaf: ??0CAutoPickupBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace NPlayerGui {
CAutoPickupBar::CAutoPickupBar(const CPlayerGuiDef& def)
    : CStatBar(def), CurrentDefIndex(0), CurrentCount(0), CurrentTimeLeft(0.0f), WaitingTimeLeft(0.0f)
{
}
}
