// CTCBulletTime::CancelForCutscene() -- mark the spell as cancelled by a cut scene and take the component off its thing
// Leaf: ?CancelForCutscene@CTCBulletTime@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079C660.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_CTCBULLETTIME_CANCELFORCUTSCENE_ONE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CTCBulletTime.h"

void CTCBulletTime::CancelForCutscene()
{
    CutSceneCancel = true;
    Pausable = false;
    GetParentThing().RemoveTC(TCI_BULLET_TIME);
}
