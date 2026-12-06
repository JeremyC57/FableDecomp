// CThingVillage::OnCreate() -- add the graphic-appearance and static-mesh components, copy the village's current graphic into the appearance component, run the game-object OnCreate and give the village 100 MaxHealth
// Leaf: ?OnCreate@CThingVillage@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083B610, length 160 bytes (plain `ret`). Vftable CThingVillage 0x012451BC slot 8.
// Agent BEH21 (2026-12-06, T3 nf305's port, the 0x00838A40 OnCreate group): onto the shared headers. engine/CThingVillage.h new _OVERRIDES
// (Ego_r.pdb + FableWin.pdb ?OnCreate@CThingVillage@@MAE_NXZ, protected virtual; ?GetCurrentGraphic@CThingVillage@@IBEPBVCEngineGraphic@@XZ
// 0x0083B520), engine/CThing.h (AddTC 0x004C9D60, PTCGraphicAppearance +0x64), engine/CThingPhysical.h (MaxHealth +0xB0),
// engine/CThingGameObject.h _OVERRIDES (?OnCreate@CThingGameObject@@MAE_NXZ 0x00838A40) and NGraphicAppearance_CTCGraphicAppearance.h
// SetMainGraphic (inline, the 14-byte copy into +0x44). Was a local model (QAE self, binding a QAE CThingGameObject::OnCreate).
// Shape: each component name is a named CCharString in its own block (built before the AddTC pushes); the appearance pointer is read
// before GetCurrentGraphic (kept in edi); the health store sits in the success arm.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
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
#define FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingVillage.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

bool CThingVillage::OnCreate()
{
    {
        CCharString name("CTCGraphicAppearance");
        AddTC(name, false, 0);
    }
    {
        CCharString name("CTCGraphicAppearanceStaticMesh");
        AddTC(name, false, 0);
    }
    NGraphicAppearance::CTCGraphicAppearance* appearance = PTCGraphicAppearance;
    appearance->SetMainGraphic(*GetCurrentGraphic());
    if (CThingGameObject::OnCreate()) {
        MaxHealth = 100.0f;
        return true;
    }
    return false;
}
