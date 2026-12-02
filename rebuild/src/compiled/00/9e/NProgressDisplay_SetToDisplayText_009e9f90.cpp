// Leaf: ?SetToDisplayText@NProgressDisplay@@YIX_N@Z
// Flags:
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#include "engine/NProgressDisplay.h"
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
    extern CCountedPointer<CAProgressDisplay> PProgressDisplay;

    void FABLE_FASTCALL SetToDisplayText(bool display)
    {
        if (!PProgressDisplay.IsNull())
            PProgressDisplay->SetToDisplayText(display);
    }
}
