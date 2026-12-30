// CThingObject::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- after the preparation of the base class: the weapon trail, the stock item and the tavern game draw what they have; then the graphic appearance, at the place of the carrier when the thing is carried
// Leaf: ?DrawPreparePrimitivesForRendering@CThingObject@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00703590, 492 bytes.
// Slot 36 of the class table of CThingObject. Callees: CThingPhysical::DrawPreparePrimitivesForRendering 0x006A64D0, CTCWeaponTrail::DrawAddWeaponTrails
// 0x0076E6A0, the LowerBound of the component map 0x0040F020 / 0x004365B0, CTCCarryable::GetCarriedPositionInfo 0x00705B00,
// CTCParticleAttachmentTracker::UpdateAttachedParticles 0x0071A9C0, CTCPhysicsBase::GetPositionInterpolator 0x006B0250 and
// GetOrientationInterpolator 0x006B0460, NGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE490.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_GETINTERPOLATORS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_CTCCARRYABLE_CARRIEDPOSITIONINTERPOLATORS
#define FABLE_RETAIL_CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DRAW
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CTCStockItem.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCParticleAttachmentTracker.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

extern bool GDrawWeaponTrails;                                      // 0x0137548E

bool CThingObject::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (CThingPhysical::DrawPreparePrimitivesForRendering(info)) {
        const CTCWeaponTrail* trail;
        if (GDrawWeaponTrails && PeekTC(TCI_WEAPON_TRAIL, &trail))
            trail->DrawAddWeaponTrails(info);
        CTCStockItem* stock_item;
        if (GetTC(&stock_item))
            stock_item->DrawPreparePrimitivesForRendering(info);
        CTCTavernGame* tavern_game;
        if (GetTC(&tavern_game))
            tavern_game->DrawPreparePrimitivesForRendering(info);
        C3DPositionInterpolator position;
        C3DOrientationInterpolator orientation;
        const CTCCarryable* carryable;
        if (PeekTC(&carryable) && carryable->IsCarried()) {
            carryable->GetCarriedPositionInfo(position, orientation, info.Interpolate.Current.WFInterpolate);
            PhysicsTC->ResetPosition(position.EndPosition);
            PhysicsTC->ResetRHSet(orientation.EndOrientation);
            CTCParticleAttachmentTracker* tracker;
            if (GetTC(&tracker))
                tracker->UpdateAttachedParticles(info.Interpolate.Current.WFInterpolate);
        } else {
            PhysicsTC->GetPositionInterpolator(position);
            PhysicsTC->GetOrientationInterpolator(orientation);
        }
        if (PTCGraphicAppearance)
            PTCGraphicAppearance->Draw(info, position, orientation);
        return true;
    }
    return false;
}
