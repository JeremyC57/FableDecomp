// Leaf: ?SummonPillarsOld@CAIStateGroup_JackOfBladesBase@@IAEXXZ
// Flags:
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACKOFBLADESBASE_SUMMONPILLARSOLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_UNPAREN
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGOBJECTDEF
#define FABLE_RETAIL_CTCANIMATINGOBJECT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackOfBladesBase.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/ThingAlive.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CThingObject.h"
#include "engine/CThingObjectDef.h"
#include "engine/CTCAnimatingObject.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CTCDParticleEmitter.h"

void CAIStateGroup_JackOfBladesBase::SummonPillarsOld()
{
    const long def_num = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("OBJECT_FRESCO_DOME_PILLAR_01");
    CThingAICreatureInit init;
    CDefPointer<const CJackOfBladesBattleDef> p_jack_def;
    GetCreature().PeekBaseDef().GetSubDef(&p_jack_def);
    CDefPointer<const CThingObjectDef> def;
    CGameDefinitionManager::Get().GetDef(def_num, &def);
    CDefPointer<const CSpecialEffectsDef> pspecial_fx;
    long fx_index = 0;
    const long num_pillars_to_summon = PillarMarkers.size();
    long pillars_summoned = 0;
    if (num_pillars_to_summon == 0)
        return;
    const float time_between_pillars = p_jack_def->TimeBetweenPillars;
    long last_summon_frame = 0;
    EAIActionReturn ret;
    do {
        const long frame = GetWorld().GetFrame();
        if ((frame - last_summon_frame) * CMainGameComponent::GetConstantFPS() > time_between_pillars) {
            last_summon_frame = frame;
            if (IS_THING_ALIVE(PillarMarkers[pillars_summoned])) {
                C3DVector create_pos = PillarMarkers[pillars_summoned]->GetPos();
                CThingObject* p_pillar = CThingObject::Create(def_num, create_pos, GetCreature().GetPlayerNumber(), 0, 0, "");
                if (p_pillar) {
                    if (IS_THING_ALIVE(PArenaCentre)) {
                        C3DVector direction_to_face = PArenaCentre->GetPos() - p_pillar->GetPos();
                        direction_to_face.Normalise();
                        p_pillar->GetPhysicsTC()->SetFacingAngleXY(direction_to_face.GetAngleXY());
                    }
                    CTCAnimatingObject* ptc_animating_object;
                    p_pillar->GetTC(&ptc_animating_object);
                    ptc_animating_object->PlayAnimation("RISE", 0, false);
                    fx_index = 0;
                    p_pillar->GetPBaseDef()->GetSubDef(&pspecial_fx);
                    if (pspecial_fx.Get()) {
                        pspecial_fx->GetEffectFromString("RISE_UP_EFFECT", fx_index);
                        if (fx_index)
                            CTCDParticleEmitter::Create(fx_index, create_pos, false);
                    }
                }
                ++pillars_summoned;
            }
        }
        ret = AIAction_PerformAction(CCreatureAction_PlayCombatAnimation(GetCreature(), "SUMMON_LOOP", true));
    } while (pillars_summoned < num_pillars_to_summon && ret != AI_ACTION_TERMINATE_PROCESS);
}
