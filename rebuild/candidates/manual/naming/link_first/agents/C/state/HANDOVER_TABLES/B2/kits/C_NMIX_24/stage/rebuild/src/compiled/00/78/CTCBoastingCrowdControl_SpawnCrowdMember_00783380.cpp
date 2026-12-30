// CTCBoastingCrowdControl::SpawnCrowdMember(const CThing& podium, const CThingMarker& marker, CThingVillage& village) -- makes one jobless villager, man or woman, near the marker, turns him to the podium and lets him belong to the village; false when the village has nobody to give
// Leaf: ?SpawnCrowdMember@CTCBoastingCrowdControl@@AAE_NABVCThing@@ABVCThingMarker@@AAVCThingVillage@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783380, 768 bytes, `ret 0xc`.
// Name: private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x22 and 2), CDefClassBase::GetSubDef<CVillagePeopleDef> 0x00512FE0, CTCBase::GetPWorldSeed 0x00686DA0, GFROR13 0x00497890, GFFloatRandom 0x004978A0, CCharString's constructor 0x0099EBF0,
//   copy constructor 0x0099EC30, destructor 0x0099EAE0 and operator= 0x0099EFB0, CThingAICreature::Create 0x00833800, CThing::GetPos 0x004C73D0, CThingCreatureBase::AutoPlaceNear 0x00665DF0, CTCVillage::AddThingToVillage 0x0065B854,
//   CThingAICreature::AutoSetupSexuality 0x008330D0, CThing::SetAsGameStatePersisted 0x004C7880, CTCPhysicsBase::SetFacingAngleXY (virtual slot 66), __CIfmod 0x00BFEB28.
// Data: BOASTING_CROWD_MEMBER_SCRIPT_NAME 0x013BADE8. The three flags set at the end: LevelPersistent +0x92 bit 4, AllowedToFollowHero +0x1C9 bit 0, FollowHeroThroughTeleporters +0x15C bit 6.
// Inline-budget: FABLE_FORCEINLINE on GFRandom and WrapAngle -- Fable.exe has both expanded here; with plain inline this function has 753 and 727 bytes.
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(atan2, fmod)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CThingMarker.h"
#include "engine/CThingVillage.h"
#include "engine/CTCVillage.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCBoastingCrowdControl.h"
#include "engine/CVillagePeopleDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
namespace { extern CCharString BOASTING_CROWD_MEMBER_SCRIPT_NAME; }             // 0x013BADE8
long __fastcall GFROR13(unsigned long value);                                   // 0x00497890
float __fastcall GFFloatRandom(float range, unsigned long* seed);               // 0x004978A0
FABLE_FORCEINLINE unsigned long GFRandom(unsigned long* seed)
{
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    return *seed;
}
FABLE_FORCEINLINE float WrapAngle(float angle)
{
    if (angle < 0.0f || angle >= 1.0f) {
        angle = (float)fmod((double)angle, 1.0);
        if (angle < 0.0f)
            angle += 1.0f;
    }
    return angle;
}

bool CTCBoastingCrowdControl::SpawnCrowdMember(const CThing& podium, const CThingMarker& marker, CThingVillage& village)
{
    CTCVillage* tcVillage;
    if (village.GetTC(&tcVillage)) {
        CDefPointer<const CVillagePeopleDef> def;
        if (tcVillage->GetParentThing().PeekBaseDef().GetSubDef(&def)) {
            if (def->MaleUnemployed == 0 && def->FemaleUnemployed == 0)
                return false;
            bool female;
            if (def->FemaleUnemployed == 0)
                female = false;
            else if (def->MaleUnemployed == 0)
                female = true;
            else
                female = (GFRandom(GetPWorldSeed()) & 1) != 0;
            CThingAICreatureInit init;
            init.ScriptName = BOASTING_CROWD_MEMBER_SCRIPT_NAME;
            init.EnableCreatureAutoPlacing = false;
            CThingAICreature* creature = CThingAICreature::Create(female ? def->FemaleUnemployed : def->MaleUnemployed, marker.GetPos(), 4, init);
            if (creature) {
                creature->AutoPlaceNear(marker.GetPos(), (GFFloatRandom(0.5f, GetPWorldSeed()) + 0.5f) * 5.0f);
                CTCPhysicsBase* physics;
                creature->GetTC(TCI_PHYSICS, &physics);
                const C3DVector& from = creature->GetPos();
                const C3DVector& to = podium.GetPos();
                physics->SetFacingAngleXY(WrapAngle((float)atan2(to.X - from.X, to.Y - from.Y) * 0.15915494f));
                tcVillage->AddThingToVillage(*creature);
                creature->AutoSetupSexuality(def->ProbabilityOfHomsexualityPerDialogueEnabledMan);
                creature->SetAsGameStatePersisted(false);
                creature->SetAsLevelPersistent(false);
                creature->SetAsAllowedToFollowHero(true);
                creature->FollowHeroThroughTeleporters = true;
                return true;
            }
        }
    }
    return false;
}
