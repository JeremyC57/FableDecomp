// Leaf: ?FrameUpdate@CModeSummonerLightningOrb@NCreatureMode@@UAEXXZ
// Flags:
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_MEMBER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CAMTOOLS_TYPED
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#include <math.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCreatureMode_CModeSummonerLightningOrb.h"
#include "engine/CCreatureAction_SummonerLightningOrbOutOf.h"
#include "engine/GFAngles.h"
#include "engine/GFCos.h"
#include "engine/GFSqr.h"
#include "engine/GFLimit.h"
#include "engine/ThingAlive.h"

void NCreatureMode::CModeSummonerLightningOrb::FrameUpdate()
{
    CTCCreatureModeManager::CModeBase::FrameUpdate();
    if (IS_THING_ALIVE(PTarget)) {
        C3DVector line = PTarget->GetPos() - GetParentThing().GetPos();
        line.Z = 0;
        line.AccurateNormalise();
        C3DVector facing = GetParentThing().GetPhysicsTC()->GetFacingVector();
        float cos_thet = line.Dot(facing);
        if (cos_thet < -1.0f) cos_thet = -1.0f;
        else if (cos_thet > 1.0f) cos_thet = 1.0f;
        float theta = GFArcCos(cos_thet);
        float max_rot_angle = 10.0f / 360.0f;
        float rot_increment = max_rot_angle;
        GFLimitUpper(rot_increment, (float)fabs(theta));
        C3DVector perp = facing.Cross(line);
        if (perp.Z > 0.0f)
            rot_increment *= -1.0f;
        facing.Rotate(C3DVector(0,0,1), rot_increment);
        GetParentThing().GetPhysicsTC()->SetRHSet(CRightHandedSet(C3DVector(0,0,1), facing));
    }
    if (--Timer == -1) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(GetParentThing());
        const float DIST_TO_SMASH_GROUND = 4.0f;
        const float DEGREES_CONE_FOR_SHOOT = 45.0f;
        bool ground_smash = false;
        if (!IS_THING_ALIVE(PTarget))
            ground_smash = true;
        else if ((PTarget->GetPos() - creature.GetPos()).GetSquaredMagnitude2D() < GFSqr(DIST_TO_SMASH_GROUND))
            ground_smash = true;
        else {
            C3DVector line_to_target = PTarget->GetPos() - creature.GetPos();
            line_to_target.Z = 0;
            if (line_to_target.IsNonZero())
                line_to_target.AccurateNormalise();
            float cos_thet = line_to_target.Dot(creature.GetPhysicsTC()->GetFacingVector());
            if (cos_thet < GFCos((float)(DEGREES_CONE_FOR_SHOOT / 360.0)))
                ground_smash = true;
        }
        if (!ground_smash) {
            if (IS_THING_ALIVE(PTarget) && PTarget->GetDefName() != "OBJECT_LPDD_FIREHEART_01") {
                const CGameCameraManager* pcam_man;
                if (GetWorld().GetGameCamera()->GetCameraManager(&pcam_man)) {
                    C3DVector int_pos;
                    C3DVector int_normal;
                    const CThing* phit_thing;
                    float cam_rad;
                    if (!pcam_man->GetCameraTools().IsLineOfSight(GetParentThing().GetPos() + C3DVector(0,0,2),
                            PTarget->GetPos() + C3DVector(0,0,2), int_pos, int_normal, cam_rad, &phit_thing,
                            static_cast<NCameraModes::CTools::ELOSTest>(NCameraModes::CTools::TEST_THINGS | NCameraModes::CTools::TEST_LANDSCAPE), false))
                        ground_smash = true;
                }
            }
        }
        if (ground_smash)
            creature.SetCurrentAction(CCreatureAction_SummonerLightningOrbOutOfGroundSmash(creature));
        else
            creature.SetCurrentAction(CCreatureAction_SummonerLightningOrbOutOf(creature, PTarget.Get()));
    }
}
