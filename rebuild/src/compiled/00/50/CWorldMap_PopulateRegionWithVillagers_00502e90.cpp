// CWorldMap::PopulateRegionWithVillagers(CThing& village) -- populate a freshly loaded village region from its CVillagePeopleDef: tally the work places and homes of the village's buildings, create the teachers, shopkeepers, market traders, tavern staff, games masters, servants and apprentices, fill the remaining homes with workers, unemployed adults and children in the def's male / female / child proportions, pick a gay villager, house everyone, pair couples and parents, then add guards, ghosts and the dummy villagers that stand in for creatures until they are needed
// Grade: RELOCATION_MATCH (B12A run 12, 2026-12-08) -- re-authored from FableWin.pdb (module world_map): its locals, scopes, statement
// forms and its 27 DoErrorMessage asserts (22 as fable_assert.h dead arms, 5 success asserts as the plain calls); no inline_depth or other
// inline controls. Retail's call / expand split of the same-TU CreateRelevantPersonAndUpdateStats (called only at the servant and apprentice
// sites 0x00504643 / 0x005047F2) is VC7.1's caller-size penalty once the caller passes 9000 IL tuples: it needs the FableWin forms and the dead
// arms (c2 inline trace: sites 3-8 a+g < 9000, sites 9/10 > 9000); the same penalty keeps the fill-loop CThingAICreatureInit ctors, the
// men_shuffled copy and the house-loop SetHomeBuilding calls out of line, as retail.
// Inferred: FableWin's four message-only DoErrorMessage arms (lines 4608 / 4613 / 4620 / 4898: no condition string) are spelled
// FABLE_RETAIL_ASSERT(!"<message>") (a constant-false dead arm). Their IL counts toward the caller size above; no bytes.
// Shared helper texts defined in this TU (same-TU COMDAT / strong copies, see NOTES): GetRelevantBuilding 0x005029A0, AddToWorkBuildingList
// 0x005003E0, AddToRelevantBuilding 0x00502B00, CreateRelevantPersonAndUpdateStats 0x004FF750 (FableWin form: village->GetParentThing()),
// STLport random_shuffle 0x005131D0 / 0x00513210 / 0x00513270 and __find 0x00511BF0.
// Pick-any: the STLport opt-ins STLP_TREE_ERASE_BODY + STLP_TREE_POSTINC (range erase 0x0051AF80), STLP_TREE_INSERT_UNIQUE_HINT_BODY +
// STLP_MAP_ORIGINAL_INSERT_BODY (map::operator[] 0x0051BF90) and STLP_RB_GLOBAL_{IN,DE}CREMENT_SIZE_BODY (0x004292C0) make every emitted
// copy with a retail address byte-equal (pass26 checker 51 EQ, callee walk 47 EQ); the leaf bytes are the same with or without them.
// Pick-any: debt -- the vftable-only ??_G of CIntelligentPointer<CThingAICreature> is emitted /O2 here; its retail owner 0x004D6931 comes
// from a size-optimised TU (`pop ecx`), so it differs by that one cleanup; every /O2 TU that constructs that pointer emits the same copy.
// Leaf: ?PopulateRegionWithVillagers@CWorldMap@@QAEXAAVCThing@@@Z
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_RELATIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCRIPTSUPERVISION
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_BULLETTIMEOVERRIDE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREDEF_SEX_TYPED
#define FABLE_RETAIL_CTHINGBUILDING_RESIDENCY
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_GAYVILLAGERS
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_POPULATE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PEEKDEFINITIONMANAGER_INLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CWORLDMAP_POPULATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_CALLS
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_GETPDEF
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE
#define FABLE_RETAIL_CTCDUMMYVILLAGER_STAT_INLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY                      // pick-any: erase(first,last) 0x0051AF80 expands erase(iterator)
#define FABLE_RETAIL_STLP_TREE_POSTINC                         // erase(first++) needs the real post-increment (else VC7.1 C4620 uses prefix ++)
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY         // pick-any: map::operator[] 0x0051BF90 (as row 0x00AD64C0)
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
// Fidelity: scaffolding, not retail -- size-pragma opt-in (EXTRA_RULES 2026-11-20): only the _Rb_global<bool> pick-any copies change
// (owner 0x004292C0 / 0x004294E2, size-optimised); the leaf grades the same without it (h11 RELOCATION_MATCH); no row-head optimize pragma.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27  // pick-any: _Rb_global<bool>::_M_increment 0x004292C0
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CTCBase.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCVillage.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CShopDef.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCTalk.h"
#include "engine/CTCDummyVillager.h"

namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }   // 0x009E9F40
#include "engine/GFRandom.h"
CCharString __fastcall GFIntToCharString(long value);                        // 0x0099F830
CCharString __fastcall operator+(const CCharString& a, const CCharString& b);    // 0x0099F570
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_MALEVOICE
#include "engine/CTCWife.h"    // CTCWife::MarriageEnabledMaleVoice, 0x013BAB2C


// FableWin.pdb LF_ENUM 0x1B57A ESimBuildingProperty (enumerators as named there; engine/CTCVillage.h forward-declares the enum).
enum ESimBuildingProperty
{
    SIM_BUILDING_PROPERTY_NULL                = 0,
    SIM_BUILDING_PROPERTY_HOME                = 1,
    SIM_BUILDING_PROPERTY_WORK_PLACE          = 2,
    SIM_BUILDING_PROPERTY_SCHOOL              = 4,
    SIM_BUILDING_PROPERTY_WAREHOUSE           = 8,
    SIM_BUILDING_PROPERTY_SHOP                = 16,
    SIM_BUILDING_PROPERTY_TAVERN              = 32,
    SIM_BUILDING_PROPERTY_GUARD_HUT           = 64,
    SIM_BUILDING_PROPERTY_FOOD_HALL           = 128,
    SIM_BUILDING_PROPERTY_MARKET_STALL        = 256,
    SIM_BUILDING_PROPERTY_SERVANTS_QUARTERS   = 512,
    SIM_BUILDING_PROPERTY_APPRENTICE_QUARTERS = 1024,
    SIM_BUILDING_PROPERTY_GAMING_AREA         = 2048,
};
enum ESex { SEX_NULL, SEX_MALE, SEX_FEMALE, NO_OF_SEXES };   // Ego_d / FableWin.pdb enumerators
#include "engine/ECreatureType.h"
#include "fable_assert.h"
bool __fastcall BuildingHasVolume(const CThingBuilding* building);     // FableWin ?BuildingHasVolume@@YI_NPBVCThingBuilding@@@Z (dead assert arms only)

#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#include "engine/CVillagePeopleDef.h"    // shared headers (were local models)
#include "engine/CBuyableHouseDef.h"
class CTCDNone {
public:
    static CThing* __fastcall Create(long defIndex, const C3DVector& pos, bool flag);   // 0x00835A20
};
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#include "engine/CThingAICreatureInit.h"    // shared header (was a local model)

// IS_THING_ALIVE<T> (FableWin.pdb ??$IS_THING_ALIVE@PAVCThingAICreature@@@@ / @PAVCThing@@@@ instantiations): the shared header's
// template, expanded for CThingAICreature*; the CThing* instantiation is the out-of-line COMDAT 0x0040DCE0 (PASS30 opt-in).
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#include "engine/ThingAlive.h"

// FableWin.pdb type 0x556F1: class CIsHouseLargerThan : public std::binary_function<const CThingBuilding*, const CThingBuilding*, bool>
// (non-POD, so the sort's CIsHouseLargerThan() temporary is not zeroed: retail 0x0050544E has no store).
class CIsHouseLargerThan : public std::binary_function<const CThingBuilding*, const CThingBuilding*, bool> {
public:
    bool operator()(const CThingBuilding* a, const CThingBuilding* b) const;
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);    // 0x004978A0
extern "C" int __cdecl rand(void);                                   // 0x00BFEB16
namespace {   // FableWin.pdb / Ego_d ??0RandFunc@?A0x37019565@@QAE@PAK@Z: this TU's anonymous namespace
struct RandFunc {
    RandFunc(unsigned long* seed) : Seed(seed) {}
    unsigned long* Seed;
    long operator()(long n) { return (long)GFFloatRandom((float)n, Seed); }
};
}

namespace std {
template <class ForwardIter1, class ForwardIter2, class T>
inline void __iter_swap(ForwardIter1 i1, ForwardIter2 i2, T*)
{
    T tmp = *i1;
    *i1 = *i2;
    *i2 = tmp;
}
template <class ForwardIter1, class ForwardIter2>
inline void iter_swap(ForwardIter1 i1, ForwardIter2 i2)
{
    __iter_swap(i1, i2, i1);
}
template <class _Distance> inline _Distance __random_number(_Distance __n) { return rand() % __n; }
template <class RandomAccessIter>
void __fastcall random_shuffle(RandomAccessIter first, RandomAccessIter last)       // 0x005131D0
{
    if (first == last) return;
    for (RandomAccessIter i = first + 1; i != last; ++i)
        iter_swap(i, first + __random_number((i - first) + 1));
}
template <class RandomAccessIter, class RandomNumberGenerator>
void __fastcall random_shuffle(RandomAccessIter first, RandomAccessIter last, RandomNumberGenerator& rand)   // 0x00513210 / 0x00513270
{
    if (first == last) return;
    for (RandomAccessIter i = first + 1; i != last; ++i)
        iter_swap(i, first + rand((i - first) + 1));
}
template <class InputIter, class T>
InputIter __fastcall __find(InputIter first, InputIter last, const T& val, const input_iterator_tag&)   // 0x00511BF0 (landed std_find_00511bf0.cpp)
{
    while (first != last && !(*first == val))
        ++first;
    return first;
}
template <class InputIter, class T>
inline InputIter __fastcall find(InputIter first, InputIter last, const T& val)
{
    return __find(first, last, val, typename iterator_traits<InputIter>::iterator_category());
}
}

inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }

typedef std::map<CThingBuilding*, std::list<CThingAICreature*> > CBuildingCreatureMap;
// 0x005029A0 (same TU; text = the landed row global_GetRelevantBuilding_005029a0.cpp on the shared headers): the building of the
// wanted kind with room left and the fewest occupants.
CThingBuilding* __fastcall GetRelevantBuilding(
    std::map<CThingBuilding*, std::list<CThingAICreature*> >& buildings, ESimBuildingProperty property, bool work, bool live)
{
    CThingBuilding* best = 0;
    std::map<CThingBuilding*, std::list<CThingAICreature*> >::iterator end = buildings.end();
    for (std::map<CThingBuilding*, std::list<CThingAICreature*> >::iterator it = buildings.begin(); it != end; ++it)
    {
        CDefPointer<const CSimBuildingDef> def = it->first->PeekPSimDefinition();
        if (!def.IsNull() && (def->Property & property))
        {
            if (!(work || live) || it->second.size() < (work ? def->WorkSpaces : def->LiveSpaces))
            {
                if (!best || buildings[it->first].size() < buildings[best].size())
                    best = it->first;
            }
        }
    }
    return best;
}
// 0x005003E0 (same TU; text = the landed row global_AddToWorkBuildingList_005003e0.cpp on the shared headers): register a worker
// with its work building, or drop a full building from the map.
void __fastcall AddToWorkBuildingList(CThingAICreature* creature,
    std::map<CThingBuilding*, std::list<CThingAICreature*> >& buildings, CThingBuilding* building)
{
    std::map<CThingBuilding*, std::list<CThingAICreature*> >::iterator it = buildings.find(building);
    CDefPointer<const CSimBuildingDef> def = it->first->PeekPSimDefinition();
    if (!def.IsNull()) {
        if (it->second.size() + 1 < (unsigned int)def->WorkSpaces)
            it->second.push_back(creature);
        else
            buildings.erase(it);
    }
}
// 0x00502B00 (same TU, defined above the row in retail; text = the landed row global_AddToRelevantBuilding_00502b00.cpp on the shared
// headers): give a villager a home. Its body is visible here so that VC7.1 sees it keeps neither the map nor the vector.
void __fastcall AddToRelevantBuilding(CThingAICreature* creature,
    std::map<CThingBuilding*, std::list<CThingAICreature*> >& occupants, std::vector<CThingBuilding*>& buildings,
    const CDefinitionManager* defs, CWorld& world)
{
    std::vector<CThingBuilding*>::iterator chosen = 0;
    long mostFree = 0;
    bool coin = GFRandom(2, world.GetWorldSeed()) == 0;
    std::vector<CThingBuilding*>::iterator it;
    for (it = buildings.begin(); it != buildings.end(); ++it) {
        CDefPointer<const CSimBuildingDef> def = (*it)->PeekPSimDefinition();
        if (def->LiveSpaces > 1 && occupants[*it].size() == 0) {
            chosen = it;
            break;
        }
    }
    if (chosen == 0) {
        for (it = buildings.begin(); it != buildings.end(); ++it) {
            CDefPointer<const CSimBuildingDef> def = (*it)->PeekPSimDefinition();
            long spaces = def->LiveSpaces - occupants[*it].size();
            if (spaces > 0) {
                if (occupants[*it].size() == 0) {
                    if (def->LiveSpaces > 1 || creature->GetCreatureType() == 1 || coin) {
                        chosen = it;
                        break;
                    }
                }
                long males = 0;
                long females = 0;
                for (std::list<CThingAICreature*>::iterator c = occupants[*it].begin(); c != occupants[*it].end(); ++c) {
                    if ((*c)->GetSex() == SEX_MALE)
                        ++males;
                    else if ((*c)->GetSex() == SEX_FEMALE)
                        ++females;
                }
                if ((females < males && creature->GetSex() == SEX_FEMALE) || (females > males && creature->GetSex() == SEX_MALE)) {
                    chosen = it;
                    break;
                }
                if (spaces > mostFree) {
                    mostFree = spaces;
                    chosen = it;
                }
            }
        }
    }
    if (chosen == 0)
        return;
    creature->SetHomeBuilding(*chosen);
    occupants[*chosen].push_back(creature);
    CDefPointer<const CSimBuildingDef> def = (*chosen)->PeekPSimDefinition();
    if (occupants[*chosen].size() == def->LiveSpaces)
        buildings.erase(chosen);
}


// 0x004FF750: create a villager of the under-represented sex (the same TU; VC7.1 expands it at the work-place sites).
CThingAICreature* __fastcall CreateRelevantPersonAndUpdateStats(float maleWeight, float femaleWeight, long maleDefIndex,
    long femaleDefIndex, long& noMales, long& noFemales, const C3DVector& pos, const CThingAICreatureInit& init,
    CTCVillage* village, std::vector<CThingAICreature*>& males, std::vector<CThingAICreature*>& females, bool listCreatures)
{
    CThingAICreature* creature = 0;
    if (noMales * femaleWeight < noFemales * maleWeight)
    {
        if (maleDefIndex)
        {
            creature = CThingAICreature::Create(maleDefIndex, pos, 4, init);
            if (listCreatures) males.push_back(creature);
            ++noMales;
        }
        else if (femaleDefIndex)
        {
            creature = CThingAICreature::Create(femaleDefIndex, pos, 4, init);
            if (listCreatures) females.push_back(creature);
            ++noFemales;
        }
    }
    else
    {
        if (femaleDefIndex)
        {
            creature = CThingAICreature::Create(femaleDefIndex, pos, 4, init);
            if (listCreatures) females.push_back(creature);
            ++noFemales;
        }
        else if (maleDefIndex)
        {
            creature = CThingAICreature::Create(maleDefIndex, pos, 4, init);
            if (listCreatures) males.push_back(creature);
            ++noMales;
        }
    }
    if (creature)
    {
        creature->SetAsAllowedToFollowHero(true);
        creature->FollowHeroThroughTeleporters = true;
        village->AddThingToVillage(*creature);
        if (!listCreatures)
        {
            CDefPointer<const CVillagePeopleDef> peopleDef;
            if (village->GetParentThing().PeekBaseDef().GetSubDef(&peopleDef))
                creature->AutoSetupSexuality(peopleDef->ProbabilityOfHomsexualityPerDialogueEnabledMan);
        }
    }
    return creature;
}

void CWorldMap::PopulateRegionWithVillagers(CThing& village)
{
    CDefPointer<const CVillagePeopleDef> pvillage_people_def;
    if (village.PeekBaseDef().GetSubDef(&pvillage_people_def))
    {
        CTCVillage* ptc_village;
        village.GetTC(&ptc_village);

        bool dont_populate_next_loaded_region = World.PopDontPopulateNextLoadedRegion();
        if (dont_populate_next_loaded_region || !pvillage_people_def->Enable)
            return;

        CBuildingCreatureMap homes_to_villagers_map;
        CBuildingCreatureMap work_places_to_villagers_map;

        float desired_male_weight = pvillage_people_def->DesiredMaleWeight;
        float desired_female_weight = pvillage_people_def->DesiredFemaleWeight;
        float desired_child_weight = pvillage_people_def->DesiredChildWeight;
        float total_weight = desired_male_weight + desired_female_weight + desired_child_weight;
        desired_male_weight /= total_weight;
        desired_female_weight /= total_weight;
        desired_child_weight /= total_weight;

        std::vector<CThingAICreature*> men;
        std::vector<CThingAICreature*> women;
        std::vector<CThingAICreature*> children;
        std::vector<CThingBuilding*> homes;
        std::vector<CThingBuilding*> empty_houses;

        long num_guards_left = pvillage_people_def->NumGuards;
        long num_ghosts_left = pvillage_people_def->NumGhosts;
        long num_home_places_left = 0;
        long num_teacher_places_left = 0;
        long num_warehouse_workers_places_left = 0;
        long num_shop_keepers_places_left = 0;
        long num_market_trader_places_left = 0;
        long num_barman_places_left = 0;
        long num_barmaid_places_left = 0;
        long num_games_master_places_left = 0;
        long num_servant_places_left = 0;
        long num_apprentice_places_left = 0;
        long num_men = 0;
        long num_women = 0;
        long num_children = 0;
        long num_boys = 0;
        long num_girls = 0;

        std::list<CIntelligentPointer<CThingAICreature> > hand_placed_villagers(ptc_village->PeekVillagePeople());

        // Existing villagers: drop the guards' buildings, register everyone else with their home and work place
        // (FableWin.pdb locals it / end_it / person / find_house / sim_building_def; VC6 for-scope prolog at FableWin +0x40C).
        if (false) {} else for (std::list<CIntelligentPointer<CThingAICreature> >::const_iterator it = ptc_village->PeekVillagePeople().begin(),
             end_it = ptc_village->PeekVillagePeople().end(); it != end_it; ++it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 1", -1.0f, false, false);
            CIntelligentPointer<CThingAICreature> person = *it;
            if (person->GetProperty() != 3)
            {
                bool find_house = false;
                if ((*it).Get()->GetWorkBuilding())
                {
                    work_places_to_villagers_map[(*it).Get()->GetWorkBuilding()].push_back((*it).Get());
                    CDefPointer<const CSimBuildingDef> sim_building_def = (*it).Get()->GetWorkBuilding()->PeekPSimDefinition();
                    if (sim_building_def.Get() && (sim_building_def->Property & SIM_BUILDING_PROPERTY_TAVERN))
                        find_house = false;
                }
                if (person->GetSex() == SEX_MALE)
                {
                    if (person->GetHomeBuilding() || find_house)
                        ++num_men;
                    if (!person->GetHomeBuilding() && find_house)
                        men.push_back((*it).Get());
                }
                else if (person->GetSex() == SEX_FEMALE)
                {
                    if (person->GetHomeBuilding() || find_house)
                        ++num_women;
                    if (!person->GetHomeBuilding() && find_house)
                        women.push_back((*it).Get());
                }
                else
                {
                    if (person->GetHomeBuilding() || find_house)
                        ++num_children;
                    if (!(*it).Get()->GetHomeBuilding() && find_house)
                        children.push_back((*it).Get());
                }
                if ((*it).Get()->GetHomeBuilding())
                {
                    homes_to_villagers_map[(*it).Get()->GetHomeBuilding()].push_back((*it).Get());
                }
                else if (find_house)
                    ++num_home_places_left;
            }
            else
            {
                if (person->GetHomeBuilding())
                {
                    FABLE_RETAIL_ASSERT(!"Somebody foolishly added a guard to a building");
                    (*it)->SetHomeBuilding(0);
                }
                if (person->GetWorkBuilding())
                {
                    FABLE_RETAIL_ASSERT(!"Somebody foolishly added a guard to a work building");
                    person->SetWorkBuilding(0);
                }
                if (!person->IsUnderScriptSupervision())
                    FABLE_RETAIL_ASSERT(!"A guard exists in the level that isn't attached to a script. Was this really intended?");
            }
        }

        // The village's buildings: free homes and work places by kind (FableWin.pdb locals building_it / building_end_it, pbuilding,
        // ptc_buyable_house, sim_building_def, empty_places (two scopes), ptc_thing_owner, games_it / games_end_it, pthing; VC6
        // for-scope prologs at FableWin +0xB03, +0xE9A, +0x1119).
        CThingBuilding* school_building = 0;
        if (false) {} else for (std::list<CIntelligentPointer<CThingBuilding> >::const_iterator building_it = ptc_village->PeekVillageBuildings().begin(),
             building_end_it = ptc_village->PeekVillageBuildings().end(); building_it != building_end_it; ++building_it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 2", -1.0f, false, false);
            CThingBuilding* pbuilding = (*building_it).Get();
            if (pbuilding && pbuilding->GetIsAvailableForResidency())
            {
                CTCBuyableHouse* ptc_buyable_house = NULL;
                if (pbuilding->GetTC(&ptc_buyable_house) && ptc_buyable_house->GetPDef()->InitiallyEmpty)
                {
                    empty_houses.push_back(pbuilding);
                    continue;
                }
                CDefPointer<const CSimBuildingDef> sim_building_def = pbuilding->PeekPSimDefinition();
                if (sim_building_def.Get())
                {
                    if (sim_building_def->Property & SIM_BUILDING_PROPERTY_HOME)
                    {
                        long empty_places = sim_building_def->LiveSpaces - homes_to_villagers_map[pbuilding].size();
                        if (empty_places > 0)
                        {
                            homes.push_back(pbuilding);
                            num_home_places_left += empty_places;
                        }
                        else
                            homes_to_villagers_map.erase(pbuilding);
                    }
                    if (sim_building_def->Property & SIM_BUILDING_PROPERTY_WORK_PLACE)
                    {
                        long empty_places = sim_building_def->WorkSpaces - work_places_to_villagers_map[pbuilding].size();
                        if (empty_places > 0)
                        {
                            if (sim_building_def->Property & SIM_BUILDING_PROPERTY_SCHOOL)
                            {
                                school_building = pbuilding;
                                num_teacher_places_left += empty_places;
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_WAREHOUSE)
                                num_warehouse_workers_places_left += empty_places;
                            else if ((sim_building_def->Property & SIM_BUILDING_PROPERTY_SHOP) && !(sim_building_def->Property & SIM_BUILDING_PROPERTY_MARKET_STALL))
                                num_shop_keepers_places_left += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_MARKET_STALL)
                                num_market_trader_places_left += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_TAVERN)
                            {
                                CTCThingOwner* ptc_thing_owner = NULL;
                                if (pbuilding->GetTC(&ptc_thing_owner))
                                {
                                    if (false) {} else for (std::list<CIntelligentPointer<CThing> >::const_iterator games_it = ptc_thing_owner->GetObjectList().begin(),
                                         games_end_it = ptc_thing_owner->GetObjectList().end(); games_it != games_end_it; ++games_it)
                                    {
                                        CThing* pthing = (*games_it).Get();
                                        if (IS_THING_ALIVE(pthing) && pthing->HasTC((ETCInterfaceType)207))
                                        {
                                            ++num_games_master_places_left;
                                            --empty_places;
                                        }
                                    }
                                }
                                FABLE_RETAIL_ASSERT(empty_places >= 2);
                                num_barman_places_left = 1;
                                num_barmaid_places_left = empty_places - 1;
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_GAMING_AREA)
                            {
                                CTCThingOwner* ptc_thing_owner = NULL;
                                if (pbuilding->GetTC(&ptc_thing_owner))
                                {
                                    if (false) {} else for (std::list<CIntelligentPointer<CThing> >::const_iterator games_it = ptc_thing_owner->GetObjectList().begin(),
                                         games_end_it = ptc_thing_owner->GetObjectList().end(); games_it != games_end_it; ++games_it)
                                    {
                                        CThing* pthing = (*games_it).Get();
                                        if (IS_THING_ALIVE(pthing) && pthing->HasTC((ETCInterfaceType)207))
                                            ++num_games_master_places_left;
                                    }
                                }
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_SERVANTS_QUARTERS)
                                num_servant_places_left += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_PROPERTY_APPRENTICE_QUARTERS)
                                num_apprentice_places_left += empty_places;
                        }
                    }
                }
            }
        }

        // Teachers.
        while (num_teacher_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 3", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_SCHOOL, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->MaleTeacher,
                pvillage_people_def->FemaleTeacher, num_men, num_women, village.GetPos(), init, ptc_village, men, women, true);
            new_person->SetAsAllowedToFollowHero(false);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_teacher_places_left;
            --num_home_places_left;
        }

        // Shopkeepers: the shop def's preferred shopkeeper when it names one.
        while (num_shop_keepers_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 4", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_SHOP, true, false);
            if (!init.WorkBuilding)
                break;
            FABLE_RETAIL_ASSERT(BuildingHasVolume(init.WorkBuilding));
            long male_def_index = pvillage_people_def->MaleShopKeeper;
            long female_def_index = pvillage_people_def->FemaleShopKeeper;
            CDefPointer<const CShopDef> shop_def;
            if (init.WorkBuilding->PeekBaseDef().GetSubDef(&shop_def) && shop_def->PreferredShopkeeper)
            {
                // FableWin +0x16AD / +0x16C5 test PreferredShopkeeper twice (FableWin.pdb block {pdef}).
                if (shop_def->PreferredShopkeeper)
                {
                    CDefPointer<const CThingCreatureDef> pdef;
                    ptc_village->GetParentThing().PeekDefinitionManager().GetDef(shop_def->PreferredShopkeeper, &pdef);
                    if (pdef->Sex == SEX_MALE)
                    {
                        male_def_index = shop_def->PreferredShopkeeper;
                        female_def_index = 0;
                    }
                    else
                    {
                        male_def_index = 0;
                        female_def_index = shop_def->PreferredShopkeeper;
                    }
                }
            }
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, male_def_index,
                female_def_index, num_men, num_women, village.GetPos(), init, ptc_village, men, women, true);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_shop_keepers_places_left;
            --num_home_places_left;
        }

        // Market traders.
        while (num_market_trader_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 5", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_MARKET_STALL, true, false);
            if (!init.WorkBuilding)
                break;
            FABLE_RETAIL_ASSERT(!BuildingHasVolume(init.WorkBuilding));
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->MaleMarketTrader,
                pvillage_people_def->FemaleMarketTrader, num_men, num_women, village.GetPos(), init, ptc_village, men, women, true);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_market_trader_places_left;
            --num_home_places_left;
        }

        // Barman.
        while (num_barman_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 6", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_TAVERN, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->MaleBarman,
                pvillage_people_def->FemaleBarman, num_men, num_women, village.GetPos(), init, ptc_village, men, women, false);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_barman_places_left;
        }

        // Barmaids.
        while (num_barmaid_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 7", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_TAVERN, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->MaleBarmaid,
                pvillage_people_def->FemaleBarmaid, num_men, num_women, village.GetPos(), init, ptc_village, men, women, false);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_barmaid_places_left;
        }

        // Games masters (a tavern's games first, else a games building).
        while (num_games_master_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 8", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_TAVERN, false, false);
            if (!init.WorkBuilding)
            {
                init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_GAMING_AREA, false, false);
                if (!init.WorkBuilding)
                    break;
            }
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->GamesMaster,
                0, num_men, num_women, village.GetPos(), init, ptc_village, men, women, false);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_games_master_places_left;
        }

        // Servants.
        while (num_servant_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 9", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_SERVANTS_QUARTERS, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight, pvillage_people_def->MaleServant,
                pvillage_people_def->FemaleServant, num_men, num_women, village.GetPos(), init, ptc_village, men, women, true);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_servant_places_left;
            --num_home_places_left;
        }

        // Apprentices, good or evil at random.
        while (num_apprentice_places_left > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 10", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_APPRENTICE_QUARTERS, true, false);
            if (!init.WorkBuilding)
                break;
            // FableWin.pdb local evil_apprentice; the def indices are conditional arguments (FableWin +0x23B2..+0x2486).
            bool evil_apprentice = GFRandom(0xffffffff, World.GetWorldSeed()) % 2 != 0;
            CThingAICreature* new_person = CreateRelevantPersonAndUpdateStats(desired_male_weight, desired_female_weight,
                evil_apprentice ? pvillage_people_def->MaleEvilApprentice : pvillage_people_def->MaleGoodApprentice,
                evil_apprentice ? pvillage_people_def->FemaleEvilApprentice : pvillage_people_def->FemaleGoodApprentice,
                num_men, num_women, village.GetPos(), init, ptc_village, men, women, true);
            AddToWorkBuildingList(new_person, work_places_to_villagers_map, init.WorkBuilding);
            --num_apprentice_places_left;
            --num_home_places_left;
        }

        if (num_home_places_left < 0)
        {
            FABLE_RETAIL_ASSERT(!"There's not enough house space for the vital jobs in this region.  No further villagers will be created.");
            return;
        }

        // Fill the remaining homes: workers or unemployed adults of the sex furthest below its share, else children (FableWin.pdb
        // locals total_people, males_left / females_left / children_left, ret, num_warehouse_workers_left_last).
        int total_people = num_men + num_women + num_children + num_home_places_left;
        while (num_home_places_left)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 11", -1.0f, false, false);
            float males_left = total_people * desired_male_weight - num_men;
            float females_left = total_people * desired_female_weight - num_women;
            float children_left = total_people * desired_child_weight - num_children;
            if (desired_male_weight == 0.0f)
                males_left = -1000.0f;
            if (desired_female_weight == 0.0f)
                females_left = -1000.0f;
            if (desired_child_weight == 0.0f)
                children_left = -1000.0f;
            CThingAICreature* ret = NULL;
            long num_warehouse_workers_left_last = num_warehouse_workers_places_left;
            FABLE_RETAIL_ASSERT(pvillage_people_def->MaleWarehouseWorker || pvillage_people_def->MaleUnemployed);
            if (males_left > females_left && males_left > children_left &&
                (pvillage_people_def->MaleWarehouseWorker || pvillage_people_def->MaleUnemployed))
            {
                if (num_warehouse_workers_places_left > 0 && pvillage_people_def->MaleWarehouseWorker)
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_WAREHOUSE, true, false);
                    ret = CThingAICreature::Create(pvillage_people_def->MaleWarehouseWorker, village.GetPos(), 4, init);
                    AddToWorkBuildingList(ret, work_places_to_villagers_map, init.WorkBuilding);
                    --num_warehouse_workers_places_left;
                }
                else
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    FABLE_RETAIL_ASSERT(pvillage_people_def->MaleUnemployed);
                    ret = CThingAICreature::Create(pvillage_people_def->MaleUnemployed, village.GetPos(), 4, init);
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    men.push_back(ret);
                ++num_men;
            }
            else if (females_left > children_left && (pvillage_people_def->FemaleWarehouseWorker || pvillage_people_def->FemaleUnemployed))
            {
                if (num_warehouse_workers_places_left > 0 && pvillage_people_def->FemaleWarehouseWorker)
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    init.WorkBuilding = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_WAREHOUSE, true, false);
                    ret = CThingAICreature::Create(pvillage_people_def->FemaleWarehouseWorker, village.GetPos(), 4, init);
                    AddToWorkBuildingList(ret, work_places_to_villagers_map, init.WorkBuilding);
                    --num_warehouse_workers_places_left;
                }
                else
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    FABLE_RETAIL_ASSERT(pvillage_people_def->FemaleUnemployed);
                    ret = CThingAICreature::Create(pvillage_people_def->FemaleUnemployed, village.GetPos(), 4, init);
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    women.push_back(ret);
                ++num_women;
            }
            else if (pvillage_people_def->FemaleChild && pvillage_people_def->MaleChild)
            {
                CThingAICreatureInit init(0, 0, false, "", "", true);
                init.EnableCreatureAutoPlacing = true;
                init.WorkBuilding = school_building;
                unsigned long coin = GFRandom(2, CMainGameComponent::Get()->GetWorldSeed());
                if ((!coin || !num_girls) && num_boys > 0)
                {
                    FABLE_RETAIL_ASSERT(pvillage_people_def->FemaleChild);
                    ret = CThingAICreature::Create(pvillage_people_def->FemaleChild, village.GetPos(), 4, init);
                    ret->SetScriptName(CCharString("girl") + GFIntToCharString(num_girls));
                    ++num_girls;
                }
                else
                {
                    FABLE_RETAIL_ASSERT(pvillage_people_def->MaleChild);
                    ret = CThingAICreature::Create(pvillage_people_def->MaleChild, village.GetPos(), 4, init);
                    ret->SetScriptName(CCharString("boy") + GFIntToCharString(num_boys));
                    ++num_boys;
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    children.push_back(ret);
                ++num_children;
            }
            FABLE_RETAIL_ASSERT(ret != NULL);
            if (ret)
            {
                ret->SetAsAllowedToFollowHero(true);
                ret->FollowHeroThroughTeleporters = true;
                ptc_village->AddThingToVillage(*ret);
            }
            --num_home_places_left;
        }

        // Sexuality of the new adults (FableWin.pdb pvillager_vector / it: do-while over men, then women, FableWin +0x36BC..+0x3822).
        std::vector<CThingAICreature*>* pvillager_vector = &men;
        do
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 12", -1.0f, false, false);
            if (false) {} else for (std::vector<CThingAICreature*>::iterator it = pvillager_vector->begin(); it != pvillager_vector->end(); ++it)
            {
                if (IS_THING_ALIVE(*it) && !(*it)->IsUnderScriptSupervision())
                    (*it)->AutoSetupSexuality(pvillage_people_def->ProbabilityOfHomsexualityPerDialogueEnabledMan);
            }
            pvillager_vector = (pvillager_vector == &men) ? &women : &children;
        } while (pvillager_vector != &children);

        // One man with the right dialogue voice is made gay when the def allows it and the village has none (FableWin.pdb
        // ptc_talk / men_shuffled / it, FableWin +0x3828..+0x3A81).
        if (pvillage_people_def->ProbabilityOfHomsexualityPerDialogueEnabledMan > 0.0f && !(ptc_village->GetNumberOfGayVillagers() > 0))
        {
            std::vector<CThingAICreature*> men_shuffled(men);
            const CTCTalk* ptc_talk;
            std::random_shuffle(men_shuffled.begin(), men_shuffled.end());
            if (false) {} else for (std::vector<CThingAICreature*>::iterator it = men_shuffled.begin(); it != men_shuffled.end(); ++it)
            {
                if (IS_THING_ALIVE(*it) && (*it)->PeekTC(&ptc_talk) && ptc_talk->GetDialogueVoice() == CTCWife::MarriageEnabledMaleVoice)
                {
                    if (!(*it)->IsUnderScriptSupervision())
                    {
                        (*it)->AutoSetupSexuality(1.0f);
                        break;
                    }
                }
            }
        }
        // Adults whose work building is also a free home live there (FableWin.pdb it / next_it, assigned_to_work_home, pwork_building,
        // homes_it, sim_building_def; FableWin +0x3A86..+0x3E84).
        pvillager_vector = &men;
        do
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 13", -1.0f, false, false);
            if (false) {} else for (std::vector<CThingAICreature*>::iterator it = pvillager_vector->begin(), next_it = it;
                 it != pvillager_vector->end(); it = next_it)
            {
                bool assigned_to_work_home = false;
                CThingBuilding* pwork_building = (*it)->GetWorkBuilding();
                if (homes_to_villagers_map.find(pwork_building) != homes_to_villagers_map.end())
                {
                    if (false) {} else for (std::vector<CThingBuilding*>::iterator homes_it = homes.begin(); homes_it != homes.end(); ++homes_it)
                    {
                        if (*homes_it == pwork_building)
                        {
                            (*it)->SetHomeBuilding(pwork_building);
                            homes_to_villagers_map[pwork_building].push_back(*it);
                            CDefPointer<const CSimBuildingDef> sim_building_def = pwork_building->PeekPSimDefinition();
                            if (homes_to_villagers_map[pwork_building].size() == sim_building_def->LiveSpaces)
                                homes.erase(homes_it);
                            assigned_to_work_home = true;
                            break;
                        }
                    }
                }
                if (assigned_to_work_home)
                    next_it = pvillager_vector->erase(it);
                else
                    ++next_it;
            }
            pvillager_vector = (pvillager_vector == &men) ? &women : &children;
        } while (pvillager_vector != &children);

        // Shuffle, then fill the largest homes first: a woman, a man, a child at a time (FableWin.pdb rand_func, i, spaces, n;
        // FableWin +0x3E8A..+0x452D).
        RandFunc rand_func(CMainGameComponent::Get()->GetWorldSeed());
        std::random_shuffle(homes.begin(), homes.end(), rand_func);
        std::random_shuffle(men.begin(), men.end(), rand_func);
        std::random_shuffle(women.begin(), women.end(), rand_func);
        std::random_shuffle(children.begin(), children.end(), rand_func);
        std::sort(homes.begin(), homes.end(), CIsHouseLargerThan());
        if (false) {} else for (std::vector<CThingBuilding*>::iterator i = homes.begin(); i != homes.end(); ++i)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 14", -1.0f, false, false);
            int spaces = 0;
            if ((*i)->PeekPSimDefinition().Get())
                spaces = (*i)->PeekPSimDefinition()->LiveSpaces;
            spaces -= homes_to_villagers_map[*i].size();
            while (spaces && (women.size() || men.size() || children.size()))
            {
                if (spaces && women.size())
                {
                    women.back()->SetHomeBuilding(*i);
                    homes_to_villagers_map[*i].push_back(women.back());
                    women.pop_back();
                    spaces--;
                }
                if (spaces && men.size())
                {
                    men.back()->SetHomeBuilding(*i);
                    homes_to_villagers_map[*i].push_back(men.back());
                    men.pop_back();
                    spaces--;
                }
                if (spaces && children.size())
                {
                    children.back()->SetHomeBuilding(*i);
                    homes_to_villagers_map[*i].push_back(children.back());
                    children.pop_back();
                    spaces--;
                }
            }
        }

        // Whoever is left goes to the most suitable house.
        if (false) {} else for (int n = 0; n < men.size() && n < women.size() && n < children.size(); n++)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 15", -1.0f, false, false);
            if (n < women.size())
                AddToRelevantBuilding(women[n], homes_to_villagers_map, homes, &PeekDefinitionManager(), World);
            if (n < men.size())
                AddToRelevantBuilding(men[n], homes_to_villagers_map, homes, &PeekDefinitionManager(), World);
            if (n < children.size())
                AddToRelevantBuilding(children[n], homes_to_villagers_map, homes, &PeekDefinitionManager(), World);
        }
        // Marry the single adults of each home and make them the parents of its children (FableWin.pdb it, plooking_for_wife,
        // plooking_for_husband, plast_dad, plast_mum, it2 / end_it2, president; FableWin +0x4536..+0x491C).
        if (false) {} else for (CBuildingCreatureMap::iterator it = homes_to_villagers_map.begin(); it != homes_to_villagers_map.end(); ++it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 16", -1.0f, false, false);
            CThingAICreature* plooking_for_wife = NULL;
            CThingAICreature* plooking_for_husband = NULL;
            CThingAICreature* plast_dad = NULL;
            CThingAICreature* plast_mum = NULL;
            if (false) {} else for (std::list<CThingAICreature*>::iterator it2 = it->second.begin(), end_it2 = it->second.end(); it2 != end_it2; ++it2)
            {
                CThingAICreature* president = *it2;
                if (president && president->GetCreatureType() == HUMAN_ADULT)
                {
                    if (president->GetSex() == SEX_MALE && !president->GetSpouseCreature())
                    {
                        if (plooking_for_husband)
                        {
                            plooking_for_husband->SetSpouseCreature(president);
                            president->SetSpouseCreature(plooking_for_husband);
                            plast_dad = president;
                            plast_mum = plooking_for_husband;
                            plooking_for_husband = NULL;
                        }
                        else
                            plooking_for_wife = president;
                    }
                    else if (president->GetSex() == SEX_FEMALE && !president->GetSpouseCreature())
                    {
                        if (plooking_for_wife)
                        {
                            plooking_for_wife->SetSpouseCreature(president);
                            president->SetSpouseCreature(plooking_for_wife);
                            plast_dad = plooking_for_wife;
                            plast_mum = president;
                            plooking_for_wife = NULL;
                        }
                        else
                            plooking_for_husband = president;
                    }
                }
            }
            if (plast_mum || plast_dad)
            {
                if (false) {} else for (std::list<CThingAICreature*>::iterator it2 = it->second.begin(), end_it2 = it->second.end(); it2 != end_it2; ++it2)
                {
                    CThingAICreature* president = *it2;
                    if (president && president->GetCreatureType() == HUMAN_CHILD &&
                        !president->GetFatherCreature() && !president->GetMotherCreature())
                    {
                        if (plast_dad)
                            president->SetFatherCreature(plast_dad);
                        if (plast_mum)
                            president->SetMotherCreature(plast_mum);
                    }
                }
            }
        }
        // Guards, then ghosts (FableWin.pdb blocks {init, new_guard} / {new_ghost, ghost, init}: the counters themselves count down,
        // FableWin +0x4921..+0x4D7B).
        if (pvillage_people_def->Guard)
        {
            while (num_guards_left > 0)
            {
                NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 17", -1.0f, false, false);
                FABLE_RETAIL_ASSERT(pvillage_people_def->Guard);
                CThingAICreatureInit init(0, 0, false, "", "", true);
                init.EnableCreatureAutoPlacing = true;
                CThingAICreature* new_guard = CThingAICreature::Create(pvillage_people_def->Guard, village.GetPos(), 4, init);
                if (IS_THING_ALIVE(new_guard))
                {
                    new_guard->SetAsAllowedToFollowHero(true);
                    new_guard->FollowHeroThroughTeleporters = true;
                    ptc_village->AddThingToVillage(*new_guard);
                }
                --num_guards_left;
            }
        }
        if (pvillage_people_def->MaleGhost || pvillage_people_def->FemaleGhost)
        {
            while (num_ghosts_left > 0)
            {
                NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 17.5", -1.0f, false, false);
                CThingAICreatureInit init(0, 0, false, "", "", true);
                init.EnableCreatureAutoPlacing = true;
                long ghost = pvillage_people_def->MaleGhost ? (pvillage_people_def->FemaleGhost ?
                    (GFRandom(2, CMainGameComponent::Get()->GetWorldSeed()) ? pvillage_people_def->FemaleGhost : pvillage_people_def->MaleGhost) :
                    pvillage_people_def->MaleGhost) : pvillage_people_def->FemaleGhost;
                CThingAICreature* new_ghost = CThingAICreature::Create(ghost, village.GetPos(), 4, init);
                if (IS_THING_ALIVE(new_ghost))
                {
                    new_ghost->SetAsAllowedToFollowHero(true);
                    new_ghost->FollowHeroThroughTeleporters = true;
                    ptc_village->AddThingToVillage(*new_ghost);
                }
                --num_ghosts_left;
            }
        }

        // Dummy villagers for the initially empty homes: they stand in until the house is bought (FableWin.pdb it / end_it,
        // sim_building_def, pbuilding, num_people_in_house, males_left / females_left / children_left, ret, ptc_owned_entity,
        // ptc_dummy_villager, work_building; FableWin +0x4D89..+0x5A77).
        if (false) {} else for (std::vector<CThingBuilding*>::iterator it = empty_houses.begin(), end_it = empty_houses.end(); it != end_it; ++it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 18", -1.0f, false, false);
            CThingBuilding* pbuilding = *it;
            CDefPointer<const CSimBuildingDef> sim_building_def = pbuilding->PeekPSimDefinition();
            if (sim_building_def.Get())
            {
                long num_people_in_house = 0;
                FABLE_RETAIL_ASSERT((sim_building_def->Property & SIM_BUILDING_PROPERTY_WORK_PLACE) == 0);
                if (sim_building_def->Property & SIM_BUILDING_PROPERTY_HOME)
                    num_people_in_house = sim_building_def->LiveSpaces;
                while (num_people_in_house)
                {
                    float males_left = total_people * desired_male_weight - num_men;
                    float females_left = total_people * desired_female_weight - num_women;
                    float children_left = total_people * desired_child_weight - num_children;
                    if (desired_male_weight == 0.0f)
                        males_left = -1000.0f;
                    if (desired_female_weight == 0.0f)
                        females_left = -1000.0f;
                    if (desired_child_weight == 0.0f)
                        children_left = -1000.0f;
                    CThing* ret = CTCDNone::Create(World.PeekDefinitionManager().GetDefGlobalIndexFromName("DUMMY_VILLAGER"), village.GetPos(), false);
                    CTCDummyVillager* ptc_dummy_villager = NULL;
                    ret->GetTC(&ptc_dummy_villager);
                    if (males_left > females_left && males_left > children_left)
                    {
                        if (num_warehouse_workers_places_left > 0 && pvillage_people_def->MaleWarehouseWorker)
                        {
                            CThingBuilding* work_building = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_WAREHOUSE, true, false);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->MaleWarehouseWorker, pbuilding, work_building, false);
                            num_warehouse_workers_places_left--;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(pvillage_people_def->MaleUnemployed);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->MaleUnemployed, pbuilding, NULL, false);
                        }
                        num_men++;
                    }
                    else if (females_left > children_left)
                    {
                        if (num_warehouse_workers_places_left > 0 && pvillage_people_def->FemaleWarehouseWorker)
                        {
                            CThingBuilding* work_building = GetRelevantBuilding(work_places_to_villagers_map, SIM_BUILDING_PROPERTY_WAREHOUSE, true, false);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->FemaleWarehouseWorker, pbuilding, work_building, false);
                            num_warehouse_workers_places_left--;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(pvillage_people_def->FemaleUnemployed);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->FemaleUnemployed, pbuilding, NULL, false);
                        }
                        num_women++;
                    }
                    else
                    {
                        if ((!GFRandom(2, CMainGameComponent::Get()->GetWorldSeed()) || !num_girls) && num_boys > 0)
                        {
                            FABLE_RETAIL_ASSERT(pvillage_people_def->FemaleChild);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->FemaleChild, pbuilding, school_building, false);
                            num_girls++;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(pvillage_people_def->MaleChild);
                            ptc_dummy_villager->SetupFromData(pvillage_people_def->MaleChild, pbuilding, school_building, false);
                            num_boys++;
                        }
                        num_children++;
                    }
                    CTCOwnedEntity* ptc_owned_entity = NULL;
                    ret->GetTC(&ptc_owned_entity);
                    ptc_owned_entity->SetPOwner(pbuilding);
                    ptc_village->AddThingToVillage(*ret);
                    num_people_in_house--;
                }
            }
        }
        // Every villager that was here before gets a dummy villager that can recreate it (FableWin.pdb it / end_it, creature, ret,
        // ptc_dummy_villager; FableWin +0x5A85..+0x5F7E).
        if (false) {} else for (std::list<CIntelligentPointer<CThingAICreature> >::const_iterator it = ptc_village->PeekVillagePeople().begin(),
             end_it = ptc_village->PeekVillagePeople().end(); it != end_it; ++it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 19", -1.0f, false, false);
            CThingAICreature* creature = it->Get();
            if (IS_THING_ALIVE(creature) &&
                std::find(hand_placed_villagers.begin(), hand_placed_villagers.end(), creature) == hand_placed_villagers.end())
            {
                CThing* ret = CTCDNone::Create(World.PeekDefinitionManager().GetDefGlobalIndexFromName("DUMMY_VILLAGER"), village.GetPos(), false);
                CTCDummyVillager* ptc_dummy_villager = NULL;
                ret->GetTC(&ptc_dummy_villager);
                ptc_dummy_villager->SetupFromVillager(*creature, false);
                ptc_village->AddThingToVillage(*ret);
            }
        }
    }
}