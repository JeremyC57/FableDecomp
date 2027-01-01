// CAIStateGroup_ApprenticeHero::PracticeSkills() -- practise on a training dummy: without a dummy just idle (true); otherwise pick the animations for the dummy type (0 strike, 1 bow, 2 spells), take the practice sword or bow in the hand, walk to the dummy and repeat 5..14 times: look at it, play the animations, now and then wander; the item is destroyed at the end
// Leaf: ?PracticeSkills@CAIStateGroup_ApprenticeHero@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092A8A0, 1082 bytes, plain ret; slot 14 of the class table 0x0128AEC4.
// Callees: GetDummy 0x0092A0C0, MoveToAppropriateDummy 0x0092A220, IsDummyTypeLegal 0x00929F70; of CAIStateGroupBase: GetPWorldSeed 0x008FCFD0,
//   CreateItem 0x008FD0A0, DestroyItem 0x008FD1B0, AIAction_DoNothing 0x0097E200, AIAction_LookAtThing 0x0097D6F0, AIAction_PerformActionAndWait
//   0x0097DB70, AIAction_MinionWander 0x0097F870; GFROR13 0x00497890 (GFRandom expanded twice); the action constructors 0x00718710, 0x008D5110, 0x008B7FF0.
// Unit: GoToLibrary 0x0092ACE0, LookAtLeaderBoard 0x0092AE70 and LookAtMap 0x0092AFE0 read the same file static LookFov and stand below; their rows include this one.
// Data: LookFov 0x0138CBA8; "OBJECT_IRON_LONGSWORD" 0x01291A50, "OBJECT_YEW_LONGBOW" 0x01291AF0, "CARRY_SLOT_RIGHT_HAND" 0x01265440,
//   "CARRY_SLOT_LEFT_HAND" 0x01265428, "ST_TRAINEE_STRIKE_DUMMY" 0x01291AD8, "ST_TRAINEE_FIRE_BOW_LOAD" 0x01291B20, "ST_TRAINEE_FIRE_BOW_RELEASE"
//   0x01291B04, "ST_TRAINEE_SPELLS" 0x01291B3C.
// Shape: as 0x0092B3E0: each practice step is `failed = name != "" && AIAction_PerformActionAndWait(...) != 2;`, the failure exits go to one `success = false`.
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
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ONE_EXPRESSION
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_SCRIPTNAME
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_GOTOLIBRARY
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATLEADERBOARD
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATMAP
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
#include <math.h>
#include "engine/CTCPhysicsBase.h"

static float LookFov = 0.01f;    // 0x0138CBA8, a static float in Ego_r.pdb, FableWin.pdb and Ego_d.pdb

bool CAIStateGroup_ApprenticeHero::PracticeSkills()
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
        CreateItem("OBJECT_IRON_LONGSWORD", "CARRY_SLOT_RIGHT_HAND");
        break;
    case 1:
        firstAnim = "ST_TRAINEE_FIRE_BOW_LOAD";
        secondAnim = "ST_TRAINEE_FIRE_BOW_RELEASE";
        CreateItem("OBJECT_YEW_LONGBOW", "CARRY_SLOT_LEFT_HAND");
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
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(PDummy), 1, LookFov) != 2)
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
    switch (Action) {
    case 0:
        DestroyItem("CARRY_SLOT_RIGHT_HAND");
        break;
    case 1:
        DestroyItem("CARRY_SLOT_LEFT_HAND");
        break;
    }
    return success;
}

// 0x0092ACE0
bool CAIStateGroup_ApprenticeHero::GoToLibrary()
{
    CThingGameObject* library = GetObjectWithScriptName("LibraryMarker");
    if (!library)
        return true;
    C3DVector centre;
    float radius;
    library->GetPhysicsTC()->GetBoundingInfo(centre, radius);
    bool reached;
    if (AIAction_MoveToPos(ACTION_REPEAT_UNTIL_FINISHED, centre, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f) != AI_ACTION_FINISHED)
        return false;
    else {
        C3DVector direction = library->GetPhysicsTC()->GetRHSet().GetForward();
        direction /= direction.GetMagnitude2D();
        const C3DVector& position = library->GetPos();
        C3DVector target = direction + position;
        if (AIAction_LookAtPos(ACTION_REPEAT_UNTIL_FINISHED, target, 0xb, LookFov) != AI_ACTION_FINISHED)
            return false;
        bool failed = AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ST_TRAINEE_PERUSE_LIBRARY", true),
            false) != AI_ACTION_FINISHED;
        return failed ? false : true;
    }
}

extern bool g_LeaderboardInUse;                 // 0x013BB6B0
// The approach distance is TU-local: the only reference to 0x013BB6AC in the whole executable is this function's
// store, so it is a file-scope static of this TU (as an extern, VC7.1 schedules the store ahead of the by-value
// vector copy; retail stores it after `push 1 ; mov ecx,esi`).
static float g_LeaderboardApproachDistance;     // 0x013BB6AC

// 0x0092AE70
bool CAIStateGroup_ApprenticeHero::LookAtLeaderBoard()
{
    if (g_LeaderboardInUse)
        return true;
    CThingGameObject* board;
    {
        CCharString name("Leaderboard");
        board = GetObjectWithScriptName(name);
    }
    CThingGameObject* marker;
    {
        CCharString name("LeaderboardMarker");
        marker = GetObjectWithScriptName(name);
    }
    if (!marker || !board)
        return true;
    C3DVector centre;
    float radius;
    marker->GetPhysicsTC()->GetBoundingInfo(centre, radius);
    bool reached;
    if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, centre, g_LeaderboardApproachDistance = 0.5f, reached, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f) != 2)
        return false;
    if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(board), 0xb, LookFov) != 2)
        return false;
    bool failed;
    {
        CCharString animation("ST_TRAINEE_LOOK_AT_MAP_TABLE");
        failed = AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), animation, true), false) != 2;
    }
    return failed ? false : true;
}

// 0x0092AFE0
bool CAIStateGroup_ApprenticeHero::LookAtMap()
{
    CThingGameObject* map = GetObjectWithScriptName("MainGuildMap");
    if (!map)
        return true;
    C3DVector centre;
    float radius;
    CTCPhysicsBase* physics = map->GetPhysicsTC();
    physics->GetBoundingInfo(centre, radius);
    bool reached;
    static float lastMapRadius;                    // 0x013BB6B4 (.bss; descriptive name, no PDB symbol found)
    lastMapRadius = radius;
    if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, centre, radius, reached, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f) != 2)
        return false;
    if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(map), 0xb, LookFov) != 2)
        return false;
    if (AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ST_TRAINEE_LOOK_AT_MAP_TABLE", true), false) != 2)
        return false;
    return true;
}