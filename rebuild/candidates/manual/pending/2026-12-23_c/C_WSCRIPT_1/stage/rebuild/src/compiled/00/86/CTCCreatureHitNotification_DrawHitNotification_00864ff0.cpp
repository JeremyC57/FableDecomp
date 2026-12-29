// Leaf: ?DrawHitNotification@CTCCreatureHitNotification@@QBEXABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING

#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CREATURE_HIT_DRAW
#define FABLE_RETAIL_C3DVECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureHitNotification.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"

void CTCCreatureHitNotification::DrawHitNotification(const CEnginePrimitivePrepareInfo& info) const
{
    long index = GetDefinitionManager().PeekGlobalDef().GraphicWeaponTrail;
    float current_time = (static_cast<double>(PeekWorld().GetFrame())) / (CMainGameComponent::GetConstantFPS());
    for (std::vector<NCreatureHitNotification::CFlash>::const_iterator it = Flashes.begin(); it != Flashes.end(); ++it) {
        const NCreatureHitNotification::CFlash& flash = *it;
        float alpha_val = 1.0f;
        info.Engine.AddPrimitive(CEnginePrimitiveWeaponTrail(
            GetParentThing().GetUniqueID(), flash.FlashGeometry, index, 0,
            CEnginePrimitiveWeaponTrail::WEAPON_TRAIL_TYPE_CREATURE, alpha_val,
            0.0f, current_time, 100.0f, 0.0f, ENGINE_INTERPOLATION_SET_DEFAULT));
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
