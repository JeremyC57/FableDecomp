// CTCTurncoat::SetTurncoatTimeLast(float seconds) -- how long the spell lasts; it starts now while the creature still resists
// Leaf: ?SetTurncoatTimeLast@CTCTurncoat@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C7810.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTURNCOAT
#include "engine/CThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCTurncoat.h"

void CTCTurncoat::SetTurncoatTimeLast(float seconds)
{
    long frames = (long)(CMainGameComponent::GetConstantFPS() * seconds);
    TurncoatTimeLast = frames;
    if (CurrentTurncoatedness < CreatureTurncoatResistance)
        WillTurncoatTimer = frames;
}
