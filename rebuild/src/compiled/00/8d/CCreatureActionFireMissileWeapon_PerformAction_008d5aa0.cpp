#define FABLE_RETAIL_CTCWEAPON_GETMISSILELOADCARRYSLOT
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
// 008d5aa0 CCreatureAction_FireMissileWeapon::PerformAction
// Flags: /Gr
// Leaf: ?PerformAction@CCreatureAction_FireMissileWeapon@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_SETLOADED
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#define FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISABLETOBEDEFLECTED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCMultiArrow.h"
#include "engine/CTCSolidToThing.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CTCAnimatingObject.h"
#define FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31
#include "engine/CCreatureAction_FireMissileWeapon.h"
#include "engine/CWorld.h"

// FableWin public ?last_shoot_frame@@3JA and the same store after CWorld::GetFrame.
extern long last_shoot_frame;

void CCreatureAction_FireMissileWeapon::PerformAction()
{
    long framey = CWorld::GetFrame();
    last_shoot_frame = framey;
    if (IS_THING_ALIVE(PCreature)) {
        {
            CTCCarrying* ptc_carry;
            if (!PCreature->GetTC(&ptc_carry))
                return;
            CThing* pcarried_thing = ptc_carry->GetThingInPrimarySlot();
            if (!IS_THING_ALIVE(pcarried_thing))
                return;
            CTCWeapon* ptc_weapon;
            if (!pcarried_thing->GetTC(&ptc_weapon))
                return;
            ptc_weapon->SetProjectileWeaponLoaded(false, 0);
        }
        PCreature->MakeNoise("SIMPLE_NOISE");
        CThing* pmissile = 0;
        CThing* pcarried_thing = 0;
        long global_index = -1;
        ReleaseMissile(&pmissile, &pcarried_thing, global_index);
        if (global_index) {
            long num_shots_to_create = 1;
            CTCMultiArrow* ptc_arrow = 0;
            if (PCreature->GetTC(&ptc_arrow) && ptc_arrow->GetShotsRemaining() > 0)
                num_shots_to_create = ptc_arrow->GetNumberInVolley();
            std::vector<std::pair<CThing*,CTCSolidToThing*> > shots_created;
            for (long c1 = 0; c1 < num_shots_to_create; ++c1) {
                CThing* pshot = 0;
                if (!pmissile) {
                    pshot = NThingShot::CreateShot(global_index, PCreature.Get(), pcarried_thing, PTarget.Get(),
                        ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef, 0, 0);
                } else {
                    pshot = NThingShot::CreateShot(*pmissile, PCreature.Get(), pcarried_thing, PTarget.Get(),
                        ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef, -1);
                    pmissile = 0;
                }
                if (IS_THING_ALIVE(pshot)) {
                    if (ptc_arrow && ptc_arrow->GetShotsRemaining() > 0) {
                        NThingShot::CTCShotDefinitionBase* ptc_orig_shot_def_base;
                        pshot->GetTC(&ptc_orig_shot_def_base);
                        CDefPointer<const CThingShotDef> pshot_def = ptc_orig_shot_def_base->GetPShotDef();
                        NThingShot::CTCShotDefinitionMultiArrow* ptc_shot =
                            GFDebugPDynamicCast(pshot->AddTC("CTCShotDefinitionMultiArrow",true,0), (NThingShot::CTCShotDefinitionMultiArrow*)0);
                        if (c1 == 0)
                            ptc_shot->SetStraightArrow(true);
                        ptc_shot->Init(pshot_def, PCreature.Get(), pcarried_thing, PTarget.Get(),
                            ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef);
                        ptc_shot->SetCanBeDeflected(false);
                    }
                    NThingShot::CTCShotDefinitionBase* ptc_shot_defn;
                    pshot->GetTC(&ptc_shot_defn);
                    if (Decapitate)
                        ptc_shot_defn->SetDecapitate(true);
                    CTCSolidToThing* ptc_solid;
                    if (pshot->GetTC(&ptc_solid)) {
                        for (std::vector<std::pair<CThing*,CTCSolidToThing*> >::iterator it = shots_created.begin(); it != shots_created.end(); ++it) {
                            ptc_solid->AddThingNotSolidTo(it->first);
                            it->second->AddThingNotSolidTo(pshot);
                        }
                        shots_created.push_back(std::make_pair(pshot, ptc_solid));
                    }
                }
                if (ptc_arrow)
                    ptc_arrow->ReleaseShot();
            }
        }
    }
    ResetCreatureUseProjectileWeaponState();
}