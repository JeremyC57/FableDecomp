// CAIStateGroup_SkillPractice::PracticeSkills() -- practise on a training dummy: without a dummy just idle (true); otherwise pick the animations for the dummy type (0 strike, 1 bow, 2 spells; strike and bow unsheathe the weapon), walk to the dummy and repeat 5..14 times: look at it, play the animations, now and then wander; the weapon is sheathed at the end
// Leaf: ?PracticeSkills@CAIStateGroup_SkillPractice@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092B3E0, length 932 bytes (+ int3 padding), plain `ret`; slot 14 of the class table 0x0128AF1C.
// Class: RTTI .?AVCAIStateGroup_SkillPractice@@ : CAIStateGroup_ApprenticeHero : CAIStateGroupBase; it adds no member (sizeof 0x30).
// Callees: of CAIStateGroup_ApprenticeHero: GetDummy 0x0092A0C0, MoveToAppropriateDummy 0x0092A220, IsDummyTypeLegal 0x00929F70; of CAIStateGroupBase:
//   GetPWorldSeed 0x008FCFD0, AIAction_DoNothing 0x0097E200, AIAction_LookAtThing 0x0097D6F0, AIAction_PerformActionAndWait 0x0097DB70,
//   AIAction_MinionWander 0x0097F870; CThingCreatureBase::GetCombatManager 0x00661ED0, CCombatManager::CreatureUnsheathWeapon 0x006EBDD0; GFROR13
//   0x00497890 (GFRandom expanded twice); the action constructors 0x00718710, 0x008D5110, 0x008B7FF0.
// Data: "ST_TRAINEE_STRIKE_DUMMY" 0x01291AD8, "ST_TRAINEE_FIRE_BOW_LOAD" 0x01291B20, "ST_TRAINEE_FIRE_BOW_RELEASE" 0x01291B04, "ST_TRAINEE_SPELLS"
//   0x01291B3C; the look speed 0.0027777f stands in the code.
// Shape: each practice step is `failed = name != "" && AIAction_PerformActionAndWait(...) != 2;` (conditional temporaries, flag bits 1/2/4/8 in ebx);
//   the failure exits go to one `success = false`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_DUMMY
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_UNSHEATH
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ReloadMissileWeapon.h"
#include "engine/CCreatureAction_FireMissileWeapon.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"
#include "engine/GFRandom.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCombatManager.h"

class CAIStateGroup_SkillPractice : public CAIStateGroup_ApprenticeHero {
protected:
    virtual bool IsRunnable();        // slot 11, 0x0092B360
    virtual bool PracticeSkills();    // slot 14, 0x0092B3E0
};

bool CAIStateGroup_SkillPractice::PracticeSkills()
{
    long repetitions = 0;
    GetDummy();
    if (PDummy == 0) {
        AIAction_DoNothing();
        return true;
    }
    CCharString firstAnim("");
    CCharString secondAnim("");
    switch (Action) {
    case 0:
        firstAnim = "ST_TRAINEE_STRIKE_DUMMY";
        GetCreature().GetCombatManager().CreatureUnsheathWeapon(GetCreature(), UNSHEATHE_MELEE_WEAPON);
        break;
    case 1:
        firstAnim = "ST_TRAINEE_FIRE_BOW_LOAD";
        secondAnim = "ST_TRAINEE_FIRE_BOW_RELEASE";
        GetCreature().GetCombatManager().CreatureUnsheathWeapon(GetCreature(), UNSHEATHE_RANGED_WEAPON);
        break;
    case 2:
        firstAnim = "ST_TRAINEE_SPELLS";
        break;
    }
    repetitions = GFRandom(10, GetPWorldSeed()) + 5;
    bool success = true;
    if (!MoveToAppropriateDummy() || !IsDummyTypeLegal(Action))
        goto failed;
    for (long i = 0; i < repetitions; ++i) {
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(PDummy), 1, 0.0027777f) != 2)
            goto failed;
        bool stepFailed;
        if (Action == 1) {
            stepFailed = firstAnim != ""
                && AIAction_PerformActionAndWait(CCreatureAction_ReloadMissileWeapon(GetCreature()), false) != 2;
            if (stepFailed)
                goto failed;
            stepFailed = secondAnim != ""
                && AIAction_PerformActionAndWait(CCreatureAction_FireMissileWeapon(GetCreature(), PDummy), false) != 2;
        } else {
            stepFailed = firstAnim != ""
                && AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), firstAnim, true), false) != 2;
            if (stepFailed)
                goto failed;
            stepFailed = secondAnim != ""
                && AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), secondAnim, true), false) != 2;
        }
        if (stepFailed)
            goto failed;
        if ((Action == 0 || Action == 2) && GFRandom(4, GetPWorldSeed()) == 0) {
            if (AIAction_MinionWander(AI_MOVEMENT_WALKING, 0) != 2 || !MoveToAppropriateDummy())
                goto failed;
        }
        if (!IsDummyTypeLegal(Action))
            goto failed;
    }
    goto done;
failed:
    success = false;
done:
    if (Action >= 0 && Action <= 1)
        GetCreature().GetCombatManager().CreatureUnsheathWeapon(GetCreature(), UNSHEATHE_NO_WEAPON);
    return success;
}
