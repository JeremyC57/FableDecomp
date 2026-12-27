// CTCStealth::UpdateHearability() -- the distance from which the thing is heard: 0 while it sneaks or stands still, else by its speed; a noise of that distance is made
// Leaf: ?UpdateHearability@CTCStealth@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007479B0, 331 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThing::GetPos 0x004C73D0, CTCStealth::GetAudibilityMultiplier 0x007475C0, CTCBase::GetDefinitionManager 0x006869D0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410,
//   CThingNoise::Create 0x008385B0, CThingNoise::SetCreator 0x008386E0; CThingCreatureBase::GetMaxWalkingSpeed (slot 79) and GetMaxJoggingSpeed (slot 80).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSTEALTHDEF_SUBDEF
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingNoise.h"
#include "engine/CTCStealth.h"
#include "engine/CStealthDef.h"
#include "engine/CGameDefinitionManager.h"

extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C

void CTCStealth::UpdateHearability()
{
    DistanceCanBeHeardFrom = 0.0f;
    if (Sneaking || PDef.IsNull())
        return;
    const CThingCreatureBase& creature = static_cast<const CThingCreatureBase&>(GetParentThing());
    C3DVector movement = creature.GetPhysicsTC()->GetPosition() - creature.GetPhysicsTC()->GetLastPosition();
    float speed_squared = movement.GetSquaredMagnitude();
    if (speed_squared > DELTA_NOTIONAL_ZERO) {
        DistanceCanBeHeardFrom = PDef->DistanceMovementCanBeHeardFrom;
        float multiplier;
        float jogging_speed = creature.GetMaxJoggingSpeed(creature.GetPos()) + DELTA_NOTIONAL_ZERO;
        if (speed_squared > jogging_speed * jogging_speed)
            multiplier = PDef->RunningNoiseMultiplier;
        else {
            float walking_speed = creature.GetMaxWalkingSpeed(creature.GetPos()) + DELTA_NOTIONAL_ZERO;
            if (speed_squared > walking_speed * walking_speed)
                multiplier = PDef->JoggingNoiseMultiplier;
            else
                multiplier = PDef->WalkingNoiseMultiplier;
        }
        DistanceCanBeHeardFrom *= multiplier;
        DistanceCanBeHeardFrom *= GetAudibilityMultiplier();
        const long noise_def_index = GetDefinitionManager().GetDefGlobalIndexFromName("SIMPLE_NOISE");
        CThingNoise* pnoise = CThingNoise::Create(noise_def_index, GetParentThing().GetPos(), DistanceCanBeHeardFrom);
        if (pnoise && !pnoise->IsDead())
            pnoise->SetCreator(GetParentThing());
    }
}
