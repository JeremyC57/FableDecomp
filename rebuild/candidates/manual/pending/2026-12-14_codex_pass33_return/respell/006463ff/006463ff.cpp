// Leaf: ?Update@CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@UAE_NXZ
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISINLIMBO_DIRECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CThingPhysical.h"
#include "engine/ThingAlive.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"

bool NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::Update()
{
    if (IS_THING_ALIVE(PThing)) {
        if (PThing->IsInLimbo())
            return true;
        ThingMapNumber = PThing->GetCurrentMapNumber();
        Value = PThing->GetHealth();
        MinValue = 0.0f;
        MaxValue = PThing->GetMaxHealth();
        if (MaxValue > MinValue && Value >= MinValue && MaxValue >= Value) {
            float fraction = Value / (MaxValue - MinValue);
            if (fraction > 1.0f)
                fraction = 1.0f;
            Colour.R = (unsigned char)((1.0f - fraction) * 255.0f);
            Colour.G = (unsigned char)(fraction * 255.0f);
            Colour.B = 0;
        }
    } else if (ThingValid && ThingUID && ThingMapNumber) {
        CWorld& world = CMainGameComponent::Get()->GetWorld();
        const CWorldMap& map = world.PeekWorldMap();
        if (map.GetLoadedRegion() == map.GetRegionNumberMapIsIn(ThingMapNumber)) {
            CThing* thing = world.GetThingManager().GetPThingWithUID(ThingUID);
            if (IS_THING_ALIVE(thing)) {
                CIntelligentPointer<const CThingPhysical> recovered(static_cast<CThingPhysical*>(thing));
                PThing = recovered;
            }
        }
    }
    return true;
}
