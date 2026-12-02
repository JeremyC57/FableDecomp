// CTCWaterWader::FrameUpdate()
// Leaf: ?FrameUpdate@CTCWaterWader@@UAEXXZ
// Flags:
// Retail-asm-helper: GFFloatToLongCeil
// Retail-asm: 0x007B60A1 `fistp dword ptr [ebp-0Ch]`
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWATERWADER_ISINWATER_PASS30
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEADPOS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_PASS22_STATICFOCAL
#define FABLE_RETAIL_DRAIN_PULSE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DCOORDI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_NOINLINE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST

#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCWaterWader.h"

void CTCWaterWader::FrameUpdate()
{
    bool ripple = false;
    bool wade = false;
    float water_height = 0.0f;
    IsInWater(ripple,wade,water_height);

    if (!OldWade && wade) {
        C3DVector particle_pos = GetParentThing().GetPos();
        particle_pos.Z = water_height;
        CTCDParticleEmitter::Create("SMALL_SPLASH",particle_pos,true);
    }
    OldWade = wade;

    if (PParticle.Get()) {
        if (!ripple) {
            CTCDParticleEmitter* ptcd_particle_emitter = 0;
            if (!PParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->EnterTimelineEnd();
            PParticle = CIntelligentPointer<CThing>(0);
        }
    } else if (ripple) {
        PParticle = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(
            "WADE_TEST",GetParentThing().GetTCGraphicAppearance()->GetStaticFocalPos(),false));
        if (IS_THING_ALIVE(PParticle.Get())) {
            CTCDParticleEmitter* ptcd_particle_emitter = 0;
            if (!PParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->AttachToThing(GetParentThing(),
                CTCDParticleEmitter::AF_MOVING | CTCDParticleEmitter::AF_FLOAT_ON_WATER,"",0,0.0f);
        }
    }

    bool waterfall = false;
    if (water_height > g_OnGroundTolerance) {
        std::vector<CThing*> markers;
        long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("MARKER_WATERFALL_SPOT");
        C2DBoxI scan_area(GetParentThing().GetPos().ToC2DCoordI(),GFFloatToLongCeil(1.5f));
        GetWorld().GetThingSearchTools().GetAllThingsInRoughArea<CThing>(
            scan_area,GFFilter_Bind2(CThingFilter_HasDefGlobalIndex(def_index),
                CThingFilter_In2DRange(GetParentThing().GetPos(),1.5f)),markers);
        waterfall = !markers.empty();
    }

    if (IS_THING_ALIVE(PWaterfallParticle)) {
        if (!waterfall) {
            PWaterfallParticle->Kill(true);
            PWaterfallParticle = CIntelligentPointer<CThing>(0);
        }
    } else if (waterfall) {
        const CThingCreatureBase& thing_creature = *GFDebugDynamicCast(&GetParentThing(),(const CThingCreatureBase*)0);
        PWaterfallParticle = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(
            "WATERFALLSPLASH",thing_creature.GetHeadPos(false),false));
        if (IS_THING_ALIVE(PWaterfallParticle)) {
            CTCDParticleEmitter* ptcd_particle_emitter = 0;
            if (!PWaterfallParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->AttachToThing(GetParentThing(),
                CTCDParticleEmitter::AF_MOVING | CTCDParticleEmitter::AF_ATTACH_HELPER,MAIN_FOCAL_POSITION_NAME,0,0.0f);
        }
    }
}
