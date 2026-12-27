// CTCEmoteIcon::SetActiveTimer(float) -- the time the emote stays, in seconds: -1 is for ever, 0 ends it
// Leaf: ?SetActiveTimer@CTCEmoteIcon@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AA50, 85 bytes, thiscall, `ret 4`.
// Callees: CTCBase::PeekComponent 0x00686D60, whose result is not used, and CMainGameComponent::ConvertSecondsToWF 0x00415FC1
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTSECONDSTOWF_DECL
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCEmoteIcon.h"
#include "engine/CMainGameComponent.h"

void CTCEmoteIcon::SetActiveTimer(float seconds)
{
    if (seconds == -1.0f)
        ActiveTimer = -1;
    else if (seconds == 0.0f)
        ActiveTimer = 0;
    else
        ActiveTimer = PeekComponent().ConvertSecondsToWF(seconds);
}
