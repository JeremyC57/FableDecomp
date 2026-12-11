// Leaf: ?JumpToSafety@CAIStateGroup_WhisperRetreat@@IAEXXZ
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_UPDATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ONEPOINTLOS

#define FABLE_RETAIL_EPIC_SPELL_ROOT_PASS31
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_WhisperSommersaultForward.h"
#include "engine/CCreatureAction_WhisperSommersaultBackward.h"
#include "engine/CAIStateGroup_WhisperRetreat.h"

void CAIStateGroup_WhisperRetreat::JumpToSafety()
{
    if (!bIsRangeAttack) {
        float jump_dis = 4.0f;
        C3DVector jump_dir = GetCreature().GetPos() - PTargetThing->GetPos();
        jump_dir.Normalise();
        C3DVector land_pos = GetCreature().GetPos() + jump_dir * jump_dis;
        bool is_jump_pos_forward = jump_dir.Dot(GetCreature().GetPhysicsTC()->GetFacingVector()) > 0.0f;
        CTCCreatureNavigation* ptc_nav;
        if (!GetCreature().GetTC(&ptc_nav)) {
            FABLE_RETAIL_ASSERT(false);
        }
        if (ptc_nav->IsPosNavLineOfSightTo(land_pos)) {
            if (is_jump_pos_forward)
                AIAction_PerformActionAndWait(CCreatureAction_WhisperSommersaultForward(GetCreature(), *PTargetThing), false);
            else
                AIAction_PerformActionAndWait(CCreatureAction_WhisperSommersaultBackward(GetCreature(), *PTargetThing), false);
        } else {
            if (!is_jump_pos_forward)
                AIAction_PerformActionAndWait(CCreatureAction_WhisperSommersaultForward(GetCreature(), *PTargetThing), false);
            else
                AIAction_PerformActionAndWait(CCreatureAction_WhisperSommersaultBackward(GetCreature(), *PTargetThing), false);
        }
    }
}
