// CTCTrophy::CTCTrophy(CThing&) -- a trophy without a running game that can be mounted; its thing gets a frame update
// Leaf: ??0CTCTrophy@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DDAE0, thiscall, `ret 4`; stores the class table 0x0125FC54 (RTTI: CTCTrophy : CTCBase). Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, malloc 0x00BFEA0E (the end nodes of the two lists), CThing::SetForceFrameUpdate 0x004C7C60.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCTROPHY_HASFRAMEUPDATE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCTrophy.h"

CTCTrophy::CTCTrophy(CThing& thing)
    : CTCBase(thing)
    , NonMinigameDeedHandle(-1)
    , MinigameInProgress(false)
    , BestWitnessesAheadToDate(0)
    , MinigameInitialFramesLeft(0)
    , MinigameCurrentFramesLeft(0)
    , MinigameStartingWitnessCount(0)
    , NumberOfWitnessesLeft(0)
    , PendingGainedWitnessSounds(0)
    , FrameForNextGainedWitnessSound(0)
    , WaitingForConfirmation(false)
    , WaitingForScore(false)
    , WaitingForTerminate(false)
    , WaitingForNextInstructionsPage(false)
    , IsGlobalTC(false)
    , CurrentInstructionsPage(0)
    , Mountable(true)
{
    if (thing.HasBaseDef() && !thing.PeekBaseDef().AlwaysFrameUpdate)
        thing.SetForceFrameUpdate(true);
}
