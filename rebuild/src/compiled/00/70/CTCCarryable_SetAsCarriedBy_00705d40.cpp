// 00705d40 CTCCarryable::SetAsCarriedBy
// Leaf: ?SetAsCarriedBy@CTCCarryable@@AAEXPAVCTCCarrying@@@Z
// Model: the shared headers only.
// Flags:
#include "fable_compiler.h"
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCARRYABLEDEF_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_SETTHINGSCANINCLUSION
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCARRYING_BYPASSFILTERS
#define FABLE_RETAIL_CTCCARRYING_RESETBYPASSFILTER
#define FABLE_RETAIL_CTCCARRYING_ISBYPASSFILTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CWORLDMAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefClassBase.h"
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CCARRYABLEDEF_TAIL
#include "engine/CCarryableDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarrying.h"
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE   // after CThing.h: there the switch selects another HasTC body
#include "engine/CTCWeaponTrail.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CWorldMap.h"
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FORCERESEND
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETALPHA
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CARRIEREFFECTS
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#define FABLE_RETAIL_CTCCARRYABLE_SETASCARRIEDBY
#define FABLE_RETAIL_CTCCARRYABLE_UPDATECARRIEDPOSITION
#include "engine/CTCCarryable.h"

void CTCCarryable::SetAsCarriedBy(CTCCarrying* carrier)
{
    if (ParentThing->HasTC(TCI_WEAPON_TRAIL))
        static_cast<CTCWeaponTrail&>(ParentThing->GetTC(TCI_WEAPON_TRAIL)).ClearAllWeaponTrails();
    if (carrier == 0) {
        UpdateCarriedPosition(true);
        ParentThing->GetPhysicsTC()->ResetInterpolation();
        PCarryingTC = 0;
        ParentThing->GetPhysicsTC()->EnablePhysics(true);
        ParentThing->SetThingScanInclusion(true);
        CWorldMap& map = GetWorldMap();
        const C3DVector& pos = ParentThing->GetPos();
        C2DCoordI coord((long)pos.X, (long)pos.Y);
        CThing& parent = *ParentThing;
        parent.SetCurrentMapNumber(map.GetMapNumberAt(coord));
        if (ParentThing->GetTCGraphicAppearance())
            ParentThing->GetTCGraphicAppearance()->RemoveAllMeshEffectsInheritedFromCarrier();
        return;
    }
    bool persist = false;
    CDefPointer<const CCarryableDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def))
        persist = def->IncludeInThingScansWhenCarried;
    ParentThing->GetPhysicsTC()->EnablePhysics(false);
    ParentThing->SetThingScanInclusion(persist);
    ParentThing->GetTCGraphicAppearance()->SetForceResendEveryRenderFrame(true);
    PCarryingTC = carrier;
    if (carrier->IsAllCarriedThingsBypassFilter())
        carrier->ResetAllCarriedThingsAsBypassFilter();
    NGraphicAppearance::CTCGraphicAppearance* carrierGraphic = carrier->GetParentThing().GetTCGraphicAppearance();
    NGraphicAppearance::CTCGraphicAppearance* graphic = ParentThing->GetTCGraphicAppearance();
    if (carrierGraphic && graphic)
        graphic->InheritMeshEffectsFromCarrier(carrierGraphic);
    {CTCVolumeContainmentTracker*tracker;
    if (carrier->GetParentThing().GetTC(&tracker))
        tracker->OnThingCarried(*ParentThing);}
    if (carrier->GetParentThing().GetTCGraphicAppearance())
        ParentThing->GetTCGraphicAppearance()->SetAlpha(carrier->GetParentThing().GetTCGraphicAppearance()->GetAlpha());
    CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
    physics->ResetPosition(carrier->GetParentThing().GetPhysicsTC()->GetPosition());
    physics->ResetRHSet(carrier->GetParentThing().GetPhysicsTC()->GetRHSet());
    physics->ResetInterpolation();
}
