// CAIStateGroup_OpinionReactionRoot::PointUpdate() -- turn to face the thing reacted to; look for a creature of our type and faction within
//   POINT_CALL_FRIEND_DISTANCE (pointing-and-calling-a-friend if there is one, else plain pointing), say "TEXT_AI_OPINION_ACT_COMMENT_ABOUT_HERO_AWE"
//   (midground layer), then play the chosen animation at the thing; true once it finished
// Retail: Fable.exe (TLC, VC7.1) @ 0x009866C0, 368 bytes: TurnToFace 0x0095EDF0; GetPos 0x004C73D0 + three __ftol2 (C3DVector::ToC2DCoordI, Y
//   then X, then the half-size) into a named C2DBoxI (centre, radius); the filter ctor 0x00986ED0 (creature, POINT_CALL_FRIEND_DISTANCE, true);
//   PeekThingSearchTools 0x008FD000 -> GetPFirstThingInRoughArea<Filter, const CThingAICreature> 0x00987430; the animation name picked by a
//   conditional; WaitForTextToLoadThenSpeak 0x0095ED80 (layer 1); PlayAnimation 0x008424F0 / AIAction_PerformActionTargetFaceAndWait 0x0097DCB0
//   with the by-value CIntelligentPointer<const CThing> conversion of ThingReactingTo inlined.
// Global: 0x013BC3AC POINT_CALL_FRIEND_DISTANCE (const float, internal linkage in the OpinionReactionRoot TU; dynamic initializer 0x01223CB0
//   stores 5.0f): FableWin.pdb S_LDATA32 POINT_CALL_FRIEND_DISTANCE at 0004:0x87E98 = 0x04AC7E98, the very float FableWin's own PointUpdate
//   (0x02C7D2F0) reads twice (0x02C7D334, 0x02C7D352), plus `POINT_CALL_FRIEND_DISTANCE$initializer$`; Ego_r.pdb S_LDATA32
//   POINT_CALL_FRIEND_DISTANCE (0003:0x20104). Declared extern const at global scope like the landed readers of such statics (0x00864170).
// Identity: Ego_r.pdb + FableWin.pdb ?PointUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, _REACTIONHANDLERS + CAIStateGroupBase.h _PEEK / _PEEK_PROTECTED, CThingSearchTools.h _FIRSTROUGH (declaration), C2DBoxI.h _RADIUS_INITIALIZERS (the inline (centre, radius) ctor COMDAT then reads EQ to retail 0x00434740 in pk_all; the Initialise form reads NEQ)).
// BEST AFTER runs/tfw (0x0097DCB0 respell): the call binds the PDB spelling that run makes the owner define.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009866c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// CAIStateGroup_OpinionReactionRoot::PointUpdate() -- turn to face the thing reacted to; look for a creature of our type and faction within
//   POINT_CALL_FRIEND_DISTANCE (pointing-and-calling-a-friend if there is one, else plain pointing), say "TEXT_AI_OPINION_ACT_COMMENT_ABOUT_HERO_AWE"
//   (midground layer), then play the chosen animation at the thing; true once it finished
// Leaf: ?PointUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009866C0, 368 bytes: TurnToFace 0x0095EDF0; GetPos 0x004C73D0 + three __ftol2 (C3DVector::ToC2DCoordI, Y
//   then X, then the half-size) into a named C2DBoxI (centre, radius); the filter ctor 0x00986ED0 (creature, POINT_CALL_FRIEND_DISTANCE, true);
//   PeekThingSearchTools 0x008FD000 -> GetPFirstThingInRoughArea<Filter, const CThingAICreature> 0x00987430; the animation name picked by a
//   conditional; WaitForTextToLoadThenSpeak 0x0095ED80 (layer 1); PlayAnimation 0x008424F0 / AIAction_PerformActionTargetFaceAndWait 0x0097DCB0
//   with the by-value CIntelligentPointer<const CThing> conversion of ThingReactingTo inlined.
// Global: 0x013BC3AC POINT_CALL_FRIEND_DISTANCE (const float, internal linkage in the OpinionReactionRoot TU; dynamic initializer 0x01223CB0
//   stores 5.0f): FableWin.pdb S_LDATA32 POINT_CALL_FRIEND_DISTANCE at 0004:0x87E98 = 0x04AC7E98, the very float FableWin's own PointUpdate
//   (0x02C7D2F0) reads twice (0x02C7D334, 0x02C7D352), plus `POINT_CALL_FRIEND_DISTANCE$initializer$`; Ego_r.pdb S_LDATA32
//   POINT_CALL_FRIEND_DISTANCE (0003:0x20104). The co-located definitions below restore the editor-proven linkage and initializer order.
// Identity: Ego_r.pdb + FableWin.pdb ?PointUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the Behaviours table initializer
//   (row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, _REACTIONHANDLERS + CAIStateGroupBase.h _PEEK / _PEEK_PROTECTED, CThingSearchTools.h _FIRSTROUGH (declaration), C2DBoxI.h _RADIUS_INITIALIZERS (the inline (centre, radius) ctor COMDAT then reads EQ to retail 0x00434740 in pk_all; the Initialise form reads NEQ)).
// BEST AFTER runs/tfw (0x0097DCB0 respell): the call binds the PDB spelling that run makes the owner define.
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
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
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_HEROIMITATION
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_REACTIONHANDLERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTROUGH
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsAICreatureMatchingTypeAndFactionNearby.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

namespace {
CCharString REACTION_MANAGER_DEF_INSTANTIATION_NAME("OPINION_REACTION_MANAGER_INSTANCE", -1);
}
namespace {
    const float COMMENT_ABOUT_HERO_TO_FRIEND_DISTANCE = 5.0f;
    const float POINT_CALL_FRIEND_DISTANCE = COMMENT_ABOUT_HERO_TO_FRIEND_DISTANCE;
}


bool CAIStateGroup_OpinionReactionRoot::PointUpdate()
{
    if (!TurnToFace())
        return false;
    bool friend_nearby;
    {
        CThingAICreature& creature = GetCreature();
        C2DBoxI area(creature.GetPos().ToC2DCoordI(), (long)POINT_CALL_FRIEND_DISTANCE);
        const CThingAICreature* pfriend;
        friend_nearby = PeekThingSearchTools().GetPFirstThingInRoughArea(area,
            CThingFilter_IsAICreatureMatchingTypeAndFactionNearby(creature, POINT_CALL_FRIEND_DISTANCE, true), &pfriend);
    }
    CCharString anim(friend_nearby ? "ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND" : "ST_OPINION_NEUTRAL_POINT_AT", -1);
    bool in_progress;
    {
        CCharString text("TEXT_AI_OPINION_ACT_COMMENT_ABOUT_HERO_AWE", -1);
        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED;
    }
    if (in_progress)
        return false;
    return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),
        ThingReactingTo, false) == AI_ACTION_FINISHED;
}
