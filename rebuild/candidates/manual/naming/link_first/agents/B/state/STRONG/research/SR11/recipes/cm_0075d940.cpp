// Leaf: ?GetOwnerBuilding@CTCCameraPointBuilding@@ABE_NPAPBVCThingBuilding@@@Z
// Option S unit for CTCCameraPointBuilding: owner 0x0075D940 GetOwnerBuilding, thin row 0x0075DAA0 IsLeafCriteriaMet (one class, one object).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDTHING
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCBase.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCCameraPointBuilding.h"
namespace NCameraModes { const CThingBuilding* __fastcall GetPBuildingThingOccupying(const CThing& thing); }   // 0x006989D0

bool CTCCameraPointBuilding::GetOwnerBuilding(const CThingBuilding** building) const
{
    const CTCOwnedEntity* powned;
    if (ParentThing->PeekTC(&powned)) {
        const CThing* powner = powned->GetPOwner();
        if (powner->GetTypeFlags() & 0x40) {
            *building = static_cast<const CThingBuilding*>(powner);
            return true;
        }
    }
    return false;
}

bool CTCCameraPointBuilding::IsLeafCriteriaMet()
{
    const CThingBuilding* building;
    const CGameCameraManager* camera_manager;
    if (PeekWorld().PeekGameCamera()->GetCameraManager(&camera_manager) && GetOwnerBuilding(&building)) {
        const CThingGameObject* observed_thing = camera_manager->GetCameraMode()->GetObservedThing();
        if (observed_thing) {
            C3DVector focal_pos = observed_thing->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
            C3DVector pos = ParentThing->GetPos();
            if (building == NCameraModes::GetPBuildingThingOccupying(*observed_thing)) {
                const CThing* hit_thing = 0;
                if (!ExitPoint && !StartPoint) {
                    float fraction;
                    C3DVector hit_normal;
                    C3DVector hit_pos;
                    if (camera_manager->GetCameraTools().IsLineOfSight(focal_pos, pos, hit_pos, hit_normal, fraction, &hit_thing, NCameraModes::CTools::TEST_ALL_BUT_CREATURES, true))
                        return true;
                }
            }
        } else {
            InMyBuilding = false;
        }
    }
    return false;
}
