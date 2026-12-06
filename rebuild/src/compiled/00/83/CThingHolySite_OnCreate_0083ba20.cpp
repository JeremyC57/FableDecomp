// CThingHolySite::OnCreate() -- copy the def's graphic into the appearance component, run CThingGameObject::OnCreate and give the site 100 health
// Leaf: ?OnCreate@CThingHolySite@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083BA20, length 78 bytes (plain `ret`). Vftable CThingHolySite 0x012452DC slot 8.
// Agent BEH21 (2026-12-06, T3 nf305's port, the 0x00838A40 OnCreate group): onto engine/CThingHolySite.h (DEFINITION: Def +0xD0,
// PeekDefinition `*Def`; new _ONCREATE, Ego_r.pdb + FableWin.pdb ?OnCreate@CThingHolySite@@MAE_NXZ, protected virtual), engine/CThing.h
// (PTCGraphicAppearance +0x64), engine/CThingPhysical.h (MaxHealth +0xB0, Health +0xB4), engine/CThingGameObject.h _OVERRIDES
// (?OnCreate@CThingGameObject@@MAE_NXZ, 0x00838A40) and NGraphicAppearance_CTCGraphicAppearance.h SetMainGraphic (inline: the 14-byte copy
// into +0x44 as three dwords and a word; CThingHolySiteDef::Graphic +0x70). Shape: the CThingBuilding::OnCreate row 0x0082D6F0. Was a local
// model (UAE self, binding a UAE CThingGameObject::OnCreate).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGHOLYSITE_DEFINITION
#define FABLE_RETAIL_CTHINGHOLYSITE_ONCREATE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingHolySite.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

bool CThingHolySite::OnCreate()
{
    PTCGraphicAppearance->SetMainGraphic(PeekDefinition().Graphic);
    if (CThingGameObject::OnCreate()) {
        MaxHealth = 100.0f;
        Health = 100.0f;
        return true;
    }
    return false;
}
