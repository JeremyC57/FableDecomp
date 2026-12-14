// Leaf: ?RemoveUndergroundMode@CCreatureAction_RiseUp@@IAEXXZ
#define FABLE_RETAIL_RISE_REMOVE_UNDERGROUND_PASS33
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCreatureAction_RiseUp.h"
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CCreatureAction_RiseUp::RemoveUndergroundMode()
{
    CTCCreatureModeManager* modes;
    PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    modes->RemoveMode(30);
    CPlayerGui::Get().GetMiniMap().UpdateMarkers(false);
}
