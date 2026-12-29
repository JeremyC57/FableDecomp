// CAIStateGroup_BanditSitRoundCampfire::Drink() -- drink a bottle by the campfire for a random 5..10 seconds, throw it away and get drunker
// Leaf: ?Drink@CAIStateGroup_BanditSitRoundCampfire@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093A8C0, length 377 bytes.
// Callees: CThingCreatureBase::SheatheAllWeapons @ 0x006647F0, CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFFloatRandom @ 0x004978A0,
//          CWorld::GetFrame @ 0x0049D870 (x2), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0
//          ("ST_SITTING_THROW_BOTTLE_AWAY" @ 0x01292598, "ST_SITTING_DRINKING_LOOP" @ 0x0129257C, "ST_SITTING_TAKE_BOTTLE_FROM_POCKET"
//          @ 0x01292558, "CARRY_SLOT_RIGHT_HAND" @ 0x01265440), the time form of the CCreatureAction_PlayIntoLoopOutOfAnimation constructor
//          @ 0x008427E0, AIAction_PerformActionAndWait @ 0x0097DB70, ~CCreatureActionBase @ 0x00693EF0 (the derived destructor is the
//          compiler's), CAIStateGroupBase::DestroyItem @ 0x008FD1B0, CVectorMap::LowerBound @ 0x0040F020 (GetTC expanded, TCI_DRUNKENNESS).
// Data: CTCDrunkenness::DrunkennessDeltaPerFrameOfDrinking @ 0x013BAE70 (DrankFrames expanded), the 2.5f cap @ 0x01292480.
// Names: Ego_r.pdb and FableWin.pdb. Shape: as Singsong 0x0093A7A0, with the start frame taken before the action.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_BEDSLEEP
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYINTOLOOPOUTOFANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_EATDRINK
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CTCDRUNKENNESS_DRANKFRAMES
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFFloatRandom.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"
#include "engine/CAIStateGroup_BanditSitRoundCampfire.h"
#include "engine/CTCDrunkenness.h"
#include "engine/CWorld.h"

bool CAIStateGroup_BanditSitRoundCampfire::Drink()
{
    GetCreature().SheatheAllWeapons();
    float duration = GFFloatRandom(5.0f, GetPWorldSeed()) + 5.0f;
    long startFrame = CWorld::GetFrame();
    EAIActionReturn result;
    {
        CCharString outAnim("ST_SITTING_THROW_BOTTLE_AWAY");
        CCharString loopAnim("ST_SITTING_DRINKING_LOOP");
        CCharString intoAnim("ST_SITTING_TAKE_BOTTLE_FROM_POCKET");
        CThingCreatureBase& creature = GetCreature();
        result = AIAction_PerformActionAndWait(
            CCreatureAction_PlayIntoLoopOutOfAnimation(creature, intoAnim, loopAnim, outAnim, duration,
                                                        false, 0, 0), false);
    }
    DestroyItem("CARRY_SLOT_RIGHT_HAND");
    CTCDrunkenness* drunk;
    if (GetCreature().GetTC(TCI_DRUNKENNESS, &drunk)) {
        drunk->DrankFrames(CWorld::GetFrame() - startFrame);
        if (drunk->GetDrunkenness() > 2.5f)
            drunk->SetDrunkenness(2.5f);
    }
    return result == AI_ACTION_FINISHED;
}
