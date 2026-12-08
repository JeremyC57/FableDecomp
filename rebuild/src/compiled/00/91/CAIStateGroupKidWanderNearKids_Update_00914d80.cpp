// CAIStateGroup_KidWanderNearKids::Update() -- repeatedly: find the nearest other child, walk to a wander position within 3m of it, idle, and wait a tick; terminate when no child is found or the walk fails
// Leaf: ?Update@CAIStateGroup_KidWanderNearKids@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00914D80, 338 bytes, `ret`; vtable 0x01289798 slot 12.
// Shape: FableWin.pdb /Od 0x02B9AC30 statement for statement (locals pnav, wander_pos, pother_child, the reached flag); FableWin's debug
//   ASSERT on the navigation GetTC is compiled out in the release build. Classes from FableWin types: CThingFilter_IsChild is
//   `: std::unary_function<CThing,bool>` with only `bool operator()(const CThingAICreature&) const` (so the temporary is not zeroed).
// Callees: CThingPhysical::PeekPos 0x006A4D00, CAIStateGroupBase::PeekThingSearchTools 0x008FD000, the GetPBestThing instance 0x00914B20
//   (landed), CThing::GetPos 0x004C73D0, CTCCreatureNavigation::GetNearbyWanderPosition 0x006CB6E0, AIAction_MoveToPos 0x0097EC00,
//   AIAction_MinionIdle 0x0097FA00, AIAction_DoNothing 0x0097E200, Terminate 0x008FCF40.
// Same-TU bodies: retail hoists the two CFilter_Bind2 reference stores out of the loop (0x00914D8C..0x00914D99) because the TU sees the
//   GetPBestThing body (the existing noinline FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY + _NULLTEST, which emit retail's 0x00914B20
//   copy) and the comparator body (its Pos is loaded before it is stored, 0x00914DFE..0x00914E14; declared only: 4 hunks). Declared
//   only, the bind stores stay in the loop (DIFFER 338v338, 14 hunks).
// Pick-any: every bound copy EQ, incl. GetPBestThing 0x00914B20 (leaf-referenced), IsIncludedInThingScans 0x0048BC40 (existing
//   FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE) and CThingCompare_Nearest::operator()<CThingAICreature> 0x0065DA97 (new add-only
//   size-pragma scaffolding opt-in FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY, owner row 0x0065DA97's own pragmas).
// Header opt-ins: new add-only FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY (engine/CThingCompare_Nearest.h, scaffolding);
//   the rest existing.
// Grade: RELOCATION_MATCH (b1208 run 20)
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONIDLE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CAISTATEGROUP_KIDWANDERNEARKIDS_VIRTUAL_MODEL
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CVectorMap.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/ECreatureType.h"
#include "engine/CAIStateGroup_KidWanderNearKids.h"

// The child filter (Ego_r.pdb / FableWin.pdb CThingFilter_IsChild, an empty filter class; no shared header). Its operator() is
// expanded only in the landed GetPBestThing instance 0x00914B20, which carries its own body.
class CThingFilter_IsChild : public std::unary_function<CThing,bool> {
public:
    bool operator()(const CThingAICreature& creature) const { return creature.GetCreatureType() == HUMAN_CHILD; }
};

void CAIStateGroup_KidWanderNearKids::Update()
{
    do {
        CTCCreatureNavigation* pnav;
        GetCreature().GetTC(&pnav);
        C3DVector wander_pos;
        CThingAICreature* pother_child;
        if (!PeekThingSearchTools().GetPBestThing(GFFilter_Bind2(CThingFilter_IsNot(GetCreature()), CThingFilter_IsChild()),
                                                  CThingCompare_Nearest(GetCreature().PeekPos()), &pother_child)) {
            Terminate();
            return;
        }
        if (pnav->GetNearbyWanderPosition(pother_child->GetPos(), 3.0f, wander_pos, false)) {
            bool reached = false;
            if (AIAction_MoveToPos(ACTION_REPEAT_UNTIL_FINISHED, wander_pos, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f)
                != AI_ACTION_FINISHED) {
                Terminate();
                return;
            }
        }
        if (AIAction_MinionIdle() != AI_ACTION_FINISHED)
            return;
    } while (AIAction_DoNothing() == AI_ACTION_IN_PROGRESS);
}