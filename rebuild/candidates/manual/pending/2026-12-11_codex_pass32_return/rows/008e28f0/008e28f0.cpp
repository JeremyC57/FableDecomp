// Leaf: ?FrameUpdate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CSpecialAbilitiesThunderLightningStormDef.h"
#include "engine/NCreatureMode_CModeThunderLightningStorm.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode.h"

namespace NCreatureMode {
void CModeThunderLightningStorm::FrameUpdate()
{
    CTCCreatureModeManager::CModeBase::FrameUpdate();
    ++Timer;
    float lifetime_in_seconds = float(Timer) / CMainGameComponent::GetConstantFPS();
    float lifetime_of_main_beams = lifetime_in_seconds - PLightningStormDef->MainBeamsStartTime;
    float total_lifetime_of_main_beams = PLightningStormDef->TotalLifetime - PLightningStormDef->MainBeamsStartTime;
    if (lifetime_of_main_beams >= 0.0f) {
        float storm_speed = PLightningStormDef->BeamRotationStartSpeed
            + (PLightningStormDef->BeamRotationEndSpeed - PLightningStormDef->BeamRotationStartSpeed)
            * (lifetime_of_main_beams / total_lifetime_of_main_beams);
        StormRotation += storm_speed / CMainGameComponent::GetConstantFPS();
        StormRadius = PLightningStormDef->StartRadius
            + (PLightningStormDef->EndRadius - PLightningStormDef->StartRadius)
            * (lifetime_of_main_beams / total_lifetime_of_main_beams);
    }
    if (lifetime_in_seconds >= PLightningStormDef->SkyBeamStartTime) {
        if (!IS_THING_ALIVE(PSkyBeam))
            CreateSkyBeam();
        if (!IS_THING_ALIVE(PHandGlow))
            CreateHandGlow();
    }
    if (lifetime_in_seconds >= PLightningStormDef->MainBeamsStartTime) {
        if (!MainBeamsCreated)
            CreateLightningBeams();
        UpdateDamage();
    }
    UpdateLightningBeams();
    if (lifetime_in_seconds > PLightningStormDef->TotalLifetime) {
        CTCCreatureModeManager* tc_mode_manager;
        GetParentThing().GetTC(&tc_mode_manager);
        tc_mode_manager->RemoveMode(MODE_THUNDER_LIGHTNING_STORM);
    }
}
}
