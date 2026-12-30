// CTCVillage::OnHeroSlept() -- after the hero sleeps: make each live villager sober (CTCDrunkenness, component 0xC3), reset the AI of every villager whom no script controls (CTCScriptedControl, component 0x1F, not active), place those of them again that need auto-placement, then reset the crier
// Leaf: ?OnHeroSlept@CTCVillage@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065935E, length 349 bytes (`leave`, plain `ret`): frame-pointer size TU,
//   `#pragma optimize("s", on)` as the landed siblings (`push 1fh ; pop ebx`).
// Callees: IS_THING_ALIVE(const CIntelligentPointer<CThingAICreature>&) 0x004AB8F0 (`__fastcall`), CBaseIntelligentPointer::
//   GetPItem 0x00A01B50, std::bitset<>::test 0x00410DE0, CVectorMap LowerBound 0x0040F020 (inlined GetTC), CTCScriptedControl::
//   IsActive 0x004C70F0, CThingAICreature::ForceAIReset 0x006D5AB0 and InitCreaturePosition 0x006D5AC0 (both
//   `mov ecx,[ecx+1a8h] ; jmp` into the brain, 0x0088BB60 / 0x0088BBB0),
//   CThingAICreature::RequiresAutoPlacement 0x00833710 (landed), CTCVillage::ResetCrier 0x00658E73 (landed).
// Layout: retail CTCVillage VillagePeople +0x2c (STLport list, bare head-node pointer; as the landed ~CTCVillage
//   0x0065B598); node {next, prev, CIntelligentPointer<CThingAICreature> +8}; CTCDrunkenness::Drunkenness +0x10.
// Shape: three walks re-reading end() through the spilled `this`; the second and third test the person fetched up
//   front, then fetch it again for the call.
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGAICREATURE_REQUIRESAUTOPLACEMENT
#define FABLE_RETAIL_CTCVILLAGE_RESETCRIER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_FORCEAIRESET_DECL
#define FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION
#define FABLE_RETAIL_CTCVILLAGE_ONHEROSLEPT
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CTCDRUNKENNESS_DRANKFRAMES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCDrunkenness.h"
#include "engine/CTCScriptedControl.h"
#include "engine/CTCVillage.h"
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004AB8F0
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCVillage::OnHeroSlept()
{
    std::list<CIntelligentPointer<CThingAICreature> >::iterator it;
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        if (IS_THING_ALIVE(*it)) {
            CTCDrunkenness* drunkenness;
            if ((*it)->GetTC(&drunkenness))
                drunkenness->SetDrunkenness(0.0f);
        }
    }
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CTCScriptedControl* control;
        if ((*it)->GetTC(&control) && !control->IsActive())
            (*it)->ForceAIReset();
    }
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CTCScriptedControl* control;
        if ((*it)->GetTC(&control) && !control->IsActive() && (*it)->RequiresAutoPlacement())
            (*it)->InitCreaturePosition();
    }
    ResetCrier();
}
