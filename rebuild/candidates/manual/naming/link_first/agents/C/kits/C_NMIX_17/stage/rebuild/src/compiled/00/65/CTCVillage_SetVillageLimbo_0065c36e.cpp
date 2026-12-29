// CTCVillage::SetVillageLimbo(bool limbo) -- records the village limbo state; entering limbo also puts every living villager that is not a scripted quest thing into limbo (kept on level unload), hands every living building's door locking to the limbo flag and locks its doors, then clears the crimes
// Leaf: ?SetVillageLimbo@CTCVillage@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065C36E, 236 bytes (`ret 4`, `leave`): size mode with a frame pointer. Ego_r.pdb `?SetVillageLimbo@CTCVillage@@QAEX_N@Z`.
// Callees: list<CIntelligentPointer<CThingAICreature> > copy constructor 0x00519420 and ~_List_base 0x00512890 (a local copy of VillagePeople); IS_THING_ALIVE of the
//   people 0x004AB8F0 and of the buildings 0x0065F8CA; CBaseIntelligentPointer::GetPItem() const 0x00A01B50; CThing::HasScriptThing() const 0x004C7E70;
//   std::bitset<274>::test 0x00410DE0 (TCI_SCRIPTED_CONTROL); CThing::SetInLimbo(bool) 0x004C8CF0; CThingBuilding::LockAllDoors(bool, bool) 0x0082DB00;
//   CTCVillage::ClearCrimes() 0x0065C2D0.
// Classes: all from the shared headers.
// Shape: the people walk runs over the copy (re-reading its head each pass), the building walk over the member; the two flags are set through the headers' inline setters.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CTCVILLAGE_VSLOTS3
#define FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE
#define FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base of the people list, as in their homes (0x005142E0, 0x00512890)
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCVillage.h"
#include "engine/ThingAlive.h"
namespace std {
template<> list<CIntelligentPointer<CThingAICreature> >::list(const list<CIntelligentPointer<CThingAICreature> >& other);   // only declared: the row calls 0x00519420
}
#pragma optimize("y", off)
#pragma optimize("s", on)

void CTCVillage::SetVillageLimbo(bool limbo)
{
    Limbo = limbo;
    if (limbo) {
        LaggyLimbo = true;
        std::list<CIntelligentPointer<CThingAICreature> > people(VillagePeople);
        for (std::list<CIntelligentPointer<CThingAICreature> >::iterator it = people.begin(); it != people.end(); ++it) {
            CIntelligentPointer<CThingAICreature>& person = *it;
            if (IS_THING_ALIVE(person)) {
                if (!person->HasScriptThing() || !person->HasTC(TCI_SCRIPTED_CONTROL)) {
                    person->SetInLimbo(true);
                    person->SetPersistOnUnloadWhenInLimbo(true);
                }
            }
        }
        for (std::list<CIntelligentPointer<CThingBuilding> >::iterator it = VillageBuildings.begin(); it != VillageBuildings.end(); ++it) {
            CIntelligentPointer<CThingBuilding>& building = *it;
            if (IS_THING_ALIVE(building)) {
                building->SetOverrideAutomaticLocking(limbo);
                building->LockAllDoors(true, false);
            }
        }
        ClearCrimes();
    }
}
