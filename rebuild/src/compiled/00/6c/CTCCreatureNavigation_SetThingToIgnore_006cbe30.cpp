// Leaf: ?SetPThingToNotAvoid@CTCCreatureNavigation@@QAEXPBVCThing@@@Z
// Ego_r 00701910 and FableWin 0247B3F0. The typed intelligent-pointer member is at +0x38.
#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#include "engine/CThing.h"
#include "engine/CTCCreatureNavigation.h"

void CTCCreatureNavigation::SetPThingToNotAvoid(const CThing* thing)
{
    PThingToNotAvoid = thing;
}