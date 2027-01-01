// CAIStateGroup_ChickenPanic::Update() -- while the last attacker is within 8 units run to the nearest flee position away from it, otherwise stand still; ends when the group is told to stop
// Leaf: ?Update@CAIStateGroup_ChickenPanic@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00911D90, 332 bytes, virtual slot 12, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0, CThingPhysical::PeekPos 0x006A4D00, CTCCreatureNavigation::GetNearestFleePosition
// 0x006CB840, CAIStateGroupBase::AIAction_MoveToPosProximity 0x0097E890, AIAction_DoNothing 0x0097E200, Terminate 0x008FCF40.
// CVectorMap::LowerBound of the components is expanded here (no call to 0x0040F020).
// Every class comes from the shared headers.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_KID_EVADE_PASS23   // CTCCreatureNavigation::GetNearestFleePosition
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ChickenPanic.h"

void CAIStateGroup_ChickenPanic::Update()
{
    CTCCreatureNavigation* ptc_navigation;
    do {
        if (!GetCreature().GetPLastAttackedByCreature())
            break;
        CThingAICreature& creature = GetCreature();
        const C3DVector& attacker_pos = creature.GetPLastAttackedByCreature()->GetPos();
        const C3DVector& pos = creature.GetPos();
        C2DVector delta;
        delta.X = pos.X - attacker_pos.X;
        delta.Y = pos.Y - attacker_pos.Y;
        float distance_squared = delta.GetSquaredMagnitude();
        if (!(distance_squared < 64.0f))
            break;
        CThingAICreature& chicken = GetCreature();
        chicken.GetTC(TCI_NAVIGATION, &ptc_navigation);
        C3DVector flee_pos;
        if (ptc_navigation->GetNearestFleePosition(chicken.GetPLastAttackedByCreature()->PeekPos(), 8.0f, flee_pos)) {
            bool reached = false;
            AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, flee_pos, 1.0f, reached, AI_MOVEMENT_RUNNING, true, false, true, 0, true, 0.0f);
        }
    } while (AIAction_DoNothing() == 4);
    Terminate();
}
