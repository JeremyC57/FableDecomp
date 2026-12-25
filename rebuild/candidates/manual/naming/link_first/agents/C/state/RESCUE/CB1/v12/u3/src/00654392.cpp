// Leaf: ??0CCrimeStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CCrimeStatBar::CCrimeStatBar(const CPlayerGuiDef& def)
    : CStatBar(def), NormalisedTimeLeft(0.0f)
{
}
}
