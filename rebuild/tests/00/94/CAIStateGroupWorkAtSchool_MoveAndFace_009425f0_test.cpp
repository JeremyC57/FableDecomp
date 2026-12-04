// Leaf: ?MoveAndFace@CAIStateGroup_WorkAtSchool@@IAE_NVC3DVector@@M0@Z
// FableWin ai_state_group_work_at_school.obj records go_to, proximity, look_at, movement, ret and nav_route_calculated.
#include "engine/fable_ai_action_enums.h"
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

#include "engine/CAIStateGroup_WorkAtSchool.h"


#include <stdio.h>
#include <string.h>
class CMoveAndFaceProbe : public CAIStateGroup_WorkAtSchool {
public:
    using CAIStateGroup_WorkAtSchool::MoveAndFace;
};
static C3DVector origin(0, 0, 0);
const C3DVector& CThing::GetPos() const { return origin; }
static int moveResults[4], lookResults[4];
static int moves, looks, errors;
static float expectedX, expectedRadius;
static EMovementType expectedMovement;

EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(
    EAIActionRepeat repeat, C3DVector pos, float radius, bool& reached,
    EMovementType movement, bool a, bool b, bool c, const CThing* leader,
    bool d, float e) {
    if (repeat != ACTION_REPEAT_CALLBACK || pos.X != expectedX ||
        radius != expectedRadius || movement != expectedMovement ||
        !a || b || !c || leader || !d || e != 0.0f || moves >= 4) ++errors;
    reached = true;
    return (EAIActionReturn)(moves < 4 ? moveResults[moves++] : AI_ACTION_FAILED);
}
EAIActionReturn CAIStateGroupBase::AIAction_LookAtPos(
    EAIActionRepeat repeat, C3DVector target, long flags, float tolerance) {
    if (repeat != ACTION_REPEAT_CALLBACK || target.X != 7.0f || flags != 0x11 ||
        tolerance != 0.0027777f || looks >= 4) ++errors;
    return (EAIActionReturn)(looks < 4 ? lookResults[looks++] : AI_ACTION_FAILED);
}
static bool exercise(CMoveAndFaceProbe* group, const C3DVector& target,
                     float radius, EMovementType movement, bool expected,
                     int expectedMoves, int expectedLooks) {
    moves = looks = 0;
    expectedX = target.X;
    expectedRadius = radius;
    expectedMovement = movement;
    return group->MoveAndFace(target, radius, C3DVector(7, 0, 0)) == expected &&
           moves == expectedMoves && looks == expectedLooks && !errors;
}
int main() {
    static unsigned long groupStorage[(sizeof(CMoveAndFaceProbe)+3)/4];
    static unsigned long brainStorage[(sizeof(CAIBrain)+3)/4];
    static unsigned long creatureStorage[(sizeof(CThingAICreature)+3)/4];
    CMoveAndFaceProbe* group = reinterpret_cast<CMoveAndFaceProbe*>(groupStorage);
    CAIBrain* brain = reinterpret_cast<CAIBrain*>(brainStorage);
    CThingAICreature* creature = reinterpret_cast<CThingAICreature*>(creatureStorage);
    memcpy(reinterpret_cast<char*>(group) + 4, &brain, sizeof(brain));
    memcpy(reinterpret_cast<char*>(brain) + 0x18, &creature, sizeof(creature));
    moveResults[0] = moveResults[1] = AI_ACTION_IN_PROGRESS;
    moveResults[2] = AI_ACTION_FINISHED;
    lookResults[0] = AI_ACTION_IN_PROGRESS;
    lookResults[1] = AI_ACTION_FINISHED;
    if (!exercise(group, C3DVector(3,4,0), 1.5f, AI_MOVEMENT_WALKING, true, 3, 2)) return 1;
    moveResults[0] = AI_ACTION_FAILED;
    if (!exercise(group, C3DVector(30,40,0), 1, AI_MOVEMENT_RUNNING, false, 1, 0)) return 1;
    moveResults[0] = AI_ACTION_FINISHED;
    lookResults[0] = AI_ACTION_TERMINATE_PROCESS;
    if (!exercise(group, C3DVector(30,40,0), 1, AI_MOVEMENT_RUNNING, false, 1, 1)) return 1;
    lookResults[0] = AI_ACTION_FINISHED;
    if (!exercise(group, C3DVector(6,8,0), 1, AI_MOVEMENT_RUNNING, true, 1, 1)) return 1;
    puts("009425f0_TEST PASS");
    return 0;
}
