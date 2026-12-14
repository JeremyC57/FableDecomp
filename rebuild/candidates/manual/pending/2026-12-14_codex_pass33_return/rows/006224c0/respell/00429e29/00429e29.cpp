// Flags: /O2 /Oy /W3
// Leaf: ??0CUIState@NUISystem@@QAE@ABV01@@Z
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#pragma optimize("y",off)
#pragma optimize("s",on)
#include "engine/NUISystem_CUIState.h"
namespace NUISystem {
CUIState::CUIState(const CUIState& other)
    : StateChangeFlag(other.StateChangeFlag), StateChangeType(other.StateChangeType), Position(other.Position),
      Zoom(other.Zoom), Colour(other.Colour), UpdateTime(other.UpdateTime), LinearChange(other.LinearChange)
{
}
}
