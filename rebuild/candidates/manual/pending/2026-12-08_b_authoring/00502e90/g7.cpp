// CWorldMap::PopulateRegionWithVillagers(CThing& village) -- populate a freshly loaded village region from its CVillagePeopleDef: tally the work places and homes of the village's buildings, create the teachers, shopkeepers, market traders, tavern staff, games masters, servants and apprentices, fill the remaining homes with workers, unemployed adults and children in the def's male / female / child proportions, pick a gay villager, house everyone, pair couples and parents, then add guards, ghosts and the dummy villagers that stand in for creatures until they are needed
// Grade: DIFFER(13587v13622) -- wfE10-15: 107 masked hunks (was 113), unmasked 172 (was 197). EVIDENCED (TIP 0x006D0830): the same-TU __find 0x00511BF0 is DEFINED in the row with the landed text (`while (first != last && !(*first == val)) ++first;`, via the existing FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW operator==; RELOCATION_MATCH at 0x00511BF0 from this file, still called). EVIDENCED: the list find at the final VillagePeople loop is STLport's inline find() forwarding to the out-of-line __find (row-local text; retail 0x00506173..0x00506190 pushes the input_iterator_tag temporary and calls 0x00511BF0 = landed std_find_00511bf0.cpp, ret 0Ch; we called find() with two stack words); the same-TU GetDef<CThingCreatureDef> COMDAT 0x00513160 visible through FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY + FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD (that body grades RELOCATION_MATCH at 0x00513160 from this file; still called; keeperDef now in ecx with retail's in-place release 0x00503ADB); visible GetSubDef<CShopDef> 0x005130A0 = retail with the new additive opt-in FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE (RELOCATION_MATCH from this file; GetSubDef<CVillagePeopleDef> 0x00512FE0 likewise); FITTED: shop else-arm `maleDefIndex = 0;` before `femaleDefIndex = ...` (c2 key tie: retail edi = male, ebx = female 0x00503A70, same instruction order). Open as before: frame-slot order, adults-loop RA / a+4 IV, teacher / shop cross-jump (scratch-register rotation at the first male Create copy, NOTES wfE10-15). Prev: DIFFER(13581v13622) -- wfE10-14: 113 masked hunks (was 223), frame 0x194 = retail, call list = retail except the teacher / shop CreateRelevant cross-jump (4/2 v 3/3 Creates). frame-slot order differs (same size; tools/502enc.py). EVIDENCED: cached list ends (retail 0x0050308A esi, 0x00503346 [esp+1c], 0x005035CA ebx, 0x00505881 [esp+94], 0x00505958 ebx; the landed same-TU GetRelevantBuilding does the same), people-loop increment after the villager dtor (0x0050331A / 0x00503326), STLport random_shuffle bodies + inline RandFunc::operator(), the three same-TU helpers defined with their landed texts (each RELOCATION_MATCH from this file at 0x005029A0 / 0x005003E0 / 0x00502B00; retail keeps houses begin/end in esi/edi across the shuffles 0x005053E6), uninitialised named sort comparator (0x0050544E: no zero store), the house-loop def test on the pointer `(*h)->PeekPSimDefinition().Get()` (0x005054A9 keeps the Object and tests it at 0x005054CF, no bool), shared engine/GFRandom.h instead of a row-local GFRandom (retail stores the coin 0x00505C56 / 0x00505FD9). FITTED: people-loop body in a nested block + trailing ++it, houses-search `found` flag (0x00505266), `if (freeSpaces)` before the fill while (0x00505539 / 0x0050557F). apprentice coin through a bool (0x0050479E stores the bool), female index assigned first (0x005047A4 loads +0x7C before +0x78). FITTED (device a): `bool listCreatures = true;` passed at the servant / apprentice CreateRelevant calls (a constant argument earns c2 a large inline credit; the named local gets both CALLED as retail 0x00504643 / 0x005047F2 with the servant indices inline in the arguments, retail 0x0050463C). Devices: 9 scoped #pragma inline_depth(0) regions (b; each measured necessary). Open: frame-slot order, adults-loop RA (a memory + a+4 IV v retail a in edi, h in [esp+48]), teacher cross-jump register pick. Prev: DIFFER(13572v13622) -- wfE10-5: call list by target = retail except the cross-jump merge of the expanded CreateRelevantPersonAndUpdateStats Creates (teacher site 4 Creates v retail 3, shopkeeper 2 v 3); frame 0x19c v 0x194; 223 masked hunks. Devices: erase(key) via STLport distance() (new opt-in FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE, evidenced: dead count loop gone as retail 0x005034BE); scoped #pragma inline_depth(0) at the servant + apprentice CreateRelevantPersonAndUpdateStats calls (retail calls 0x004FF750 at 0x00504643 / 0x005047F2; servant def indices hoisted to locals like the apprentice site), the five fill-loop CThingAICreatureInit decls (retail calls 0x004FACD0 x5), the candidates vector copy (retail calls 0x00514350) and the three house-loop SetHomeBuilding calls (retail calls 0x00512210 x3; back() hoisted to a named local) -- FITTED inline-budget devices, see NOTES wfE10-5. Was: DIFFER(13933v13622) -- wfE10: compiles again on today's headers (re-based chunk-879 opt-ins, hdr/README.md); call list = retail except the inline-budget sites: servant CreateRelevantPersonAndUpdateStats (retail calls 0x004FF750 at 0x0050459x; ours expands), female vector<CThingAICreature*>::push_back (retail expands, ours calls 0x00517A10); scoped inline_depth(0) on the servant call gives 13837 but expands the apprentice site; /d2inlT70 13625 (more hunks)
// DIFFER(13821v13622) md 2902 / mdf 1434 (v21, 54 grades): call sequence matches retail in every DisplayProgress segment except 2 inline-budget sites (P9 CreateRelevantPersonAndUpdateStats 0x004FF750 inline in ours, called in retail; P11 female vector<CThingAICreature*>::push_back called 0x00517A10 in ours, inline in retail) -- forcing P9 out (inline_depth(0)) frees budget and cascades P12 vector copy / P14 SetHomeBuilding inline (v18 md 3056); rest is c2prio colouring (esi=0 / edi=peopleDef swapped) and frame 0x19C v 0x194
// Next: find a spelling that both outlines P9 and keeps P12/P14 out (e.g. P9 via a non-inline helper TU-order change, or /d2inlT bisect with the P9 pragma present); then re-read c2prio for the esi/edi swap (peopleDef CDefPointer lifetime / declaration point) and the 8-byte frame excess (two dead locals?) H40j (1 grade): SRC_FAIL on HEAD, 11 errors, all header debt -- the hand879 opt-ins (pending/2026-11-08_linux_hand879/hdr: 9 headers) are not in HEAD under these names. Rebase first: CMAINGAMECOMPONENT_WORLDSEED -> HEAD _SAMPLEBANK_WORLDSEED (GetWorldSeed), CTHINGBUILDING_SIMDEF -> HEAD _PEEKSIMDEF (PeekPSimDefinition); CThingAICreature RELATIONS (SetFather/Mother/SpouseCreature + getters) needs an hdr/ block; CWorld POPULATE (PopDontPopulateNextLoadedRegion 0x0049DBD0) and CWorld::PeekDefinitionManager (lines 970 / 1028) need hdr/ blocks too. H40k (1 grade): still SRC_FAIL on HEAD + overlay (11 errors: CThingAICreature Set*Creature, CMainGameComponent::GetWorldSeed, CThingBuilding::PeekPSimDefinition, CWorld World / PeekDefinitionManager); the hand879 hdr blocks (pending/2026-11-08_linux_hand879/hdr) still need porting as #ifdef additions onto HEAD copies.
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
#define FABLE_RETAIL_CTCVILLAGE_GAYVILLAGERS
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_POPULATE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLDMAP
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
extern CCharString g_CCharString_013bab2c;                                   // 0x013BAB2C the gay-candidate dialogue voice


enum ESimBuildingProperty
{
    SIM_BUILDING_HOME            = 0x001,
    SIM_BUILDING_WORKPLACE       = 0x002,
    SIM_BUILDING_SCHOOL          = 0x004,
    SIM_BUILDING_WORKSHOP        = 0x008,
    SIM_BUILDING_SHOP            = 0x010,
    SIM_BUILDING_TAVERN          = 0x020,
    SIM_BUILDING_MARKET          = 0x100,
    SIM_BUILDING_SERVANTS        = 0x200,
    SIM_BUILDING_APPRENTICES     = 0x400,
    SIM_BUILDING_GAMES           = 0x800,
};
enum ESex { SEX_NONE = 0, SEX_MALE = 1, SEX_FEMALE = 2 };
#include "engine/ECreatureType.h"
#include "fable_assert.h"
bool __fastcall BuildingHasVolume(const CThingBuilding* building);     // FableWin ?BuildingHasVolume@@YI_NPBVCThingBuilding@@@Z (dead assert arms only)

class CVillagePeopleDef : public CDefClassBase {                     // Ego_r.pdb members (retail = Ego_r: no container before them)
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CVillagePeopleDef", -1); }
    bool  Enable;                                                    // +0x25
    float DesiredMaleWeight;                                         // +0x28
    float DesiredFemaleWeight;                                       // +0x2c
    float DesiredChildWeight;                                        // +0x30
    float ProbabilityOfHomsexualityPerDialogueEnabledMan;            // +0x34
    long  MaleTeacher, FemaleTeacher;                                // +0x38
    long  MaleShopKeeper, FemaleShopKeeper;                          // +0x40
    long  MaleMarketTrader, FemaleMarketTrader;                      // +0x48
    long  MaleBarman, FemaleBarman;                                  // +0x50
    long  MaleBarmaid, FemaleBarmaid;                                // +0x58
    long  MaleWarehouseWorker, FemaleWarehouseWorker;                // +0x60
    long  MaleServant, FemaleServant;                                // +0x68
    long  MaleGoodApprentice, FemaleGoodApprentice;                  // +0x70
    long  MaleEvilApprentice, FemaleEvilApprentice;                  // +0x78
    long  MaleUnemployed, FemaleUnemployed;                          // +0x80
    long  MaleChild, FemaleChild;                                    // +0x88
    long  GamesMaster;                                               // +0x90
    long  Guard;                                                     // +0x94
    long  MaleGhost, FemaleGhost;                                    // +0x98
    long  NumGuards;                                                 // +0xa0
    long  NumGhosts;                                                 // +0xa4
};
class CBuyableHouseDef : public CDefClassBase {
public:
    bool IsBuyable;                                                  // +0x25
    bool InitiallyEmpty;                                             // +0x26
};
class CTCDNone {
public:
    static CThing* __fastcall Create(long defIndex, const C3DVector& pos, bool flag);   // 0x00835A20
};
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#include "engine/CThingAICreatureInit.h"    // shared header (was a local model)

template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);  // ??$IS_THING_ALIVE@PAVCThing@@@@YI_NABQAVCThing@@@Z 0x0040DCE0

class CIsHouseLargerThan {
public:
    bool operator()(const CThingBuilding* a, const CThingBuilding* b) const;
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);    // 0x004978A0
extern "C" int __cdecl rand(void);                                   // 0x00BFEB16
struct RandFunc {
    unsigned long* Seed;
    long operator()(long n) { return (long)GFFloatRandom((float)n, Seed); }
};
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
            if (village->ParentThing->PeekBaseDef().GetSubDef(&peopleDef))
                creature->AutoSetupSexuality(peopleDef->ProbabilityOfHomsexualityPerDialogueEnabledMan);
        }
    }
    return creature;
}

void CWorldMap::PopulateRegionWithVillagers(CThing& village)
{
    CDefPointer<const CVillagePeopleDef> peopleDef;
    if (village.PeekBaseDef().GetSubDef(&peopleDef))
    {
        CTCVillage* villageTC;
        village.GetTC((ETCInterfaceType)34, &villageTC);

        if (World.PopDontPopulateNextLoadedRegion() || !peopleDef->Enable)
            return;

        CBuildingCreatureMap homeBuildings;
        CBuildingCreatureMap workBuildings;

        float maleWeight = peopleDef->DesiredMaleWeight;
        float femaleWeight = peopleDef->DesiredFemaleWeight;
        float childWeight = peopleDef->DesiredChildWeight;
        float totalWeight = childWeight + femaleWeight + maleWeight;
        float normaliser = 1.0f / totalWeight;
        maleWeight *= normaliser;
        femaleWeight *= normaliser;
        childWeight *= normaliser;

        std::vector<CThingAICreature*> males;
        std::vector<CThingAICreature*> females;
        std::vector<CThingAICreature*> children;
        std::vector<CThingBuilding*> houses;
        std::vector<CThingBuilding*> emptyHouses;

        long noGuards = peopleDef->NumGuards;
        long noGhosts = peopleDef->NumGhosts;
        long homeSpaces = 0;
        long schoolSpaces = 0;
        long workshopSpaces = 0;
        long shopSpaces = 0;
        long marketSpaces = 0;
        long barmanSpaces = 0;
        long barmaidSpaces = 0;
        long gamesMasterSpaces = 0;
        long servantSpaces = 0;
        long apprenticeSpaces = 0;
        long noMales = 0;
        long noFemales = 0;
        long noChildren = 0;
        long noBoys = 0;
        long noGirls = 0;

        std::list<CIntelligentPointer<CThingAICreature> > originalVillagers(villageTC->VillagePeople);

        // Existing villagers: drop the guards' buildings, register everyone else with their home and work place.
        std::list<CIntelligentPointer<CThingAICreature> >::iterator end = villageTC->VillagePeople.end();
        for (std::list<CIntelligentPointer<CThingAICreature> >::iterator it = villageTC->VillagePeople.begin();
             it != end; )
        {
            {
                NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 1", -1.0f, false, false);
                CIntelligentPointer<CThingAICreature> villager = *it;
                if (villager->GetProperty() != 3)
                {
                    if ((*it)->GetWorkBuilding())
                    {
                        CThingAICreature* worker = (*it).Get();
                        CThingBuilding* work = (*it)->GetWorkBuilding();
                        // Inline-budget: retail calls list<CThingAICreature*>::push_back 0x004AC4B0 out of line in this loop
    #pragma inline_depth(0)
                        workBuildings[work].push_back(worker);
    #pragma inline_depth()
                        (*it)->GetWorkBuilding()->PeekPSimDefinition();
                    }
                    if (villager->GetSex() == SEX_MALE)
                    {
                        if (villager->GetHomeBuilding())
                            ++noMales;
                        villager->GetHomeBuilding();
                    }
                    else if (villager->GetSex() == SEX_FEMALE)
                    {
                        if (villager->GetHomeBuilding())
                            ++noFemales;
                        villager->GetHomeBuilding();
                    }
                    else
                    {
                        if (villager->GetHomeBuilding())
                            ++noChildren;
                        (*it)->GetHomeBuilding();
                    }
                    if ((*it)->GetHomeBuilding())
                    {
                        CThingAICreature* resident = (*it).Get();
                        CThingBuilding* home = (*it)->GetHomeBuilding();
    #pragma inline_depth(0)
                        homeBuildings[home].push_back(resident);
    #pragma inline_depth()
                    }
                }
                else
                {
                    if (villager->GetHomeBuilding())
                        (*it)->SetHomeBuilding(0);
                    if (villager->GetWorkBuilding())
                        villager->SetWorkBuilding(0);
                    villager->IsUnderScriptSupervision();
                }
            }
            ++it;
        }

        // The village's buildings: free homes and work places by kind (FableWin.pdb locals building_it / building_end_it, pbuilding,
        // ptc_buyable_house, sim_building_def, empty_places (two scopes), ptc_thing_owner, games_it / games_end_it, pthing; VC6
        // for-scope prologs at FableWin +0xB03, +0xE9A, +0x1119).
        CThingBuilding* school = 0;
        if (false) {} else for (std::list<CIntelligentPointer<CThingBuilding> >::const_iterator building_it = villageTC->PeekVillageBuildings().begin(),
             building_end_it = villageTC->PeekVillageBuildings().end(); building_it != building_end_it; ++building_it)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 2", -1.0f, false, false);
            CThingBuilding* pbuilding = (*building_it).Get();
            if (pbuilding && pbuilding->GetIsAvailableForResidency())
            {
                CTCBuyableHouse* ptc_buyable_house = NULL;
                if (pbuilding->GetTC((ETCInterfaceType)213, &ptc_buyable_house) && ptc_buyable_house->GetPDef()->InitiallyEmpty)
                {
                    emptyHouses.push_back(pbuilding);
                    continue;
                }
                CDefPointer<const CSimBuildingDef> sim_building_def = pbuilding->PeekPSimDefinition();
                if (sim_building_def.Get())
                {
                    if (sim_building_def->Property & SIM_BUILDING_HOME)
                    {
                        long empty_places = sim_building_def->LiveSpaces - homeBuildings[pbuilding].size();
                        if (empty_places > 0)
                        {
                            houses.push_back(pbuilding);
                            homeSpaces += empty_places;
                        }
                        else
                            homeBuildings.erase(pbuilding);
                    }
                    if (sim_building_def->Property & SIM_BUILDING_WORKPLACE)
                    {
                        long empty_places = sim_building_def->WorkSpaces - workBuildings[pbuilding].size();
                        if (empty_places > 0)
                        {
                            if (sim_building_def->Property & SIM_BUILDING_SCHOOL)
                            {
                                school = pbuilding;
                                schoolSpaces += empty_places;
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_WORKSHOP)
                                workshopSpaces += empty_places;
                            else if ((sim_building_def->Property & SIM_BUILDING_SHOP) && !(sim_building_def->Property & SIM_BUILDING_MARKET))
                                shopSpaces += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_MARKET)
                                marketSpaces += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_TAVERN)
                            {
                                CTCThingOwner* ptc_thing_owner = NULL;
                                if (pbuilding->GetTC((ETCInterfaceType)33, &ptc_thing_owner))
                                {
                                    if (false) {} else for (std::list<CIntelligentPointer<CThing> >::const_iterator games_it = ptc_thing_owner->GetObjectList().begin(),
                                         games_end_it = ptc_thing_owner->GetObjectList().end(); games_it != games_end_it; ++games_it)
                                    {
                                        CThing* pthing = (*games_it).Get();
                                        if (IS_THING_ALIVE(pthing) && pthing->HasTC((ETCInterfaceType)207))
                                        {
                                            ++gamesMasterSpaces;
                                            --empty_places;
                                        }
                                    }
                                }
                                FABLE_RETAIL_ASSERT(empty_places >= 2);
                                barmanSpaces = 1;
                                barmaidSpaces = empty_places - 1;
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_GAMES)
                            {
                                CTCThingOwner* ptc_thing_owner = NULL;
                                if (pbuilding->GetTC((ETCInterfaceType)33, &ptc_thing_owner))
                                {
                                    if (false) {} else for (std::list<CIntelligentPointer<CThing> >::const_iterator games_it = ptc_thing_owner->GetObjectList().begin(),
                                         games_end_it = ptc_thing_owner->GetObjectList().end(); games_it != games_end_it; ++games_it)
                                    {
                                        CThing* pthing = (*games_it).Get();
                                        if (IS_THING_ALIVE(pthing) && pthing->HasTC((ETCInterfaceType)207))
                                            ++gamesMasterSpaces;
                                    }
                                }
                            }
                            else if (sim_building_def->Property & SIM_BUILDING_SERVANTS)
                                servantSpaces += empty_places;
                            else if (sim_building_def->Property & SIM_BUILDING_APPRENTICES)
                                apprenticeSpaces += empty_places;
                        }
                    }
                }
            }
        }

        // Teachers.
        while (schoolSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 3", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_SCHOOL, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->MaleTeacher,
                peopleDef->FemaleTeacher, noMales, noFemales, village.GetPos(), init, villageTC, males, females, true);
            creature->SetAsAllowedToFollowHero(false);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --schoolSpaces;
            --homeSpaces;
        }

        // Shopkeepers: the shop def's preferred shopkeeper when it names one.
        while (shopSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 4", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_SHOP, true, false);
            if (!init.WorkBuilding)
                break;
            FABLE_RETAIL_ASSERT(BuildingHasVolume(init.WorkBuilding));
            long maleDefIndex = peopleDef->MaleShopKeeper;
            long femaleDefIndex = peopleDef->FemaleShopKeeper;
            CDefPointer<const CShopDef> shopDef;
            if (init.WorkBuilding->PeekBaseDef().GetSubDef(&shopDef) && shopDef->PreferredShopkeeper)
            {
                CDefPointer<const CThingCreatureDef> keeperDef;
                villageTC->ParentThing->PeekDefinitionManager().GetDef(shopDef->PreferredShopkeeper, &keeperDef);
                if (keeperDef->Sex == SEX_MALE)
                {
                    maleDefIndex = shopDef->PreferredShopkeeper;
                    femaleDefIndex = 0;
                }
                else
                {
                    maleDefIndex = 0;
                    femaleDefIndex = shopDef->PreferredShopkeeper;
                }
            }
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, maleDefIndex,
                femaleDefIndex, noMales, noFemales, village.GetPos(), init, villageTC, males, females, true);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --shopSpaces;
            --homeSpaces;
        }

        // Market traders.
        while (marketSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 5", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_MARKET, true, false);
            if (!init.WorkBuilding)
                break;
            FABLE_RETAIL_ASSERT(!BuildingHasVolume(init.WorkBuilding));
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->MaleMarketTrader,
                peopleDef->FemaleMarketTrader, noMales, noFemales, village.GetPos(), init, villageTC, males, females, true);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --marketSpaces;
            --homeSpaces;
        }

        // Barman.
        while (barmanSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 6", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_TAVERN, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->MaleBarman,
                peopleDef->FemaleBarman, noMales, noFemales, village.GetPos(), init, villageTC, males, females, false);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --barmanSpaces;
        }

        // Barmaids.
        while (barmaidSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 7", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_TAVERN, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->MaleBarmaid,
                peopleDef->FemaleBarmaid, noMales, noFemales, village.GetPos(), init, villageTC, males, females, false);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --barmaidSpaces;
        }

        // Games masters (a tavern's games first, else a games building).
        while (gamesMasterSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 8", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_TAVERN, false, false);
            if (!init.WorkBuilding)
            {
                init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_GAMES, false, false);
                if (!init.WorkBuilding)
                    break;
            }
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->GamesMaster,
                0, noMales, noFemales, village.GetPos(), init, villageTC, males, females, false);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --gamesMasterSpaces;
        }

        // Servants.
        while (servantSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 9", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_SERVANTS, true, false);
            if (!init.WorkBuilding)
                break;
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, peopleDef->MaleServant,
                peopleDef->FemaleServant, noMales, noFemales, village.GetPos(), init, villageTC, males, females, true);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --servantSpaces;
            --homeSpaces;
        }

        // Apprentices, good or evil at random.
        while (apprenticeSpaces > 0)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 10", -1.0f, false, false);
            CThingAICreatureInit init(0, 0, false, "", "", true);
            init.EnableCreatureAutoPlacing = true;
            init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_APPRENTICES, true, false);
            if (!init.WorkBuilding)
                break;
            long maleDefIndex;
            long femaleDefIndex;
            bool evil = (GFRandom(0xffffffff, World.GetWorldSeed()) & 1) != 0;
            if (evil)
            {
                femaleDefIndex = peopleDef->FemaleEvilApprentice;
                maleDefIndex = peopleDef->MaleEvilApprentice;
            }
            else
            {
                femaleDefIndex = peopleDef->FemaleGoodApprentice;
                maleDefIndex = peopleDef->MaleGoodApprentice;
            }
            CThingAICreature* creature = CreateRelevantPersonAndUpdateStats(maleWeight, femaleWeight, maleDefIndex,
                femaleDefIndex, noMales, noFemales, village.GetPos(), init, villageTC, males, females, true);
            AddToWorkBuildingList(creature, workBuildings, init.WorkBuilding);
            --apprenticeSpaces;
            --homeSpaces;
        }

        if (homeSpaces < 0)
        {
            FABLE_RETAIL_ASSERT(!"There's not enough house space for the vital jobs in this region.  No further villagers will be created.");
            return;
        }

        // Fill the remaining homes: workers or unemployed adults of the sex furthest below its share, else children (FableWin.pdb
        // locals total_people, males_left / females_left / children_left, ret, num_warehouse_workers_left_last).
        int total_people = noMales + noFemales + noChildren + homeSpaces;
        while (homeSpaces)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 11", -1.0f, false, false);
            float males_left = total_people * maleWeight - noMales;
            float females_left = total_people * femaleWeight - noFemales;
            float children_left = total_people * childWeight - noChildren;
            if (maleWeight == 0.0f)
                males_left = -1000.0f;
            if (femaleWeight == 0.0f)
                females_left = -1000.0f;
            if (childWeight == 0.0f)
                children_left = -1000.0f;
            CThingAICreature* ret = NULL;
            long num_warehouse_workers_left_last = workshopSpaces;
            FABLE_RETAIL_ASSERT(peopleDef->MaleWarehouseWorker || peopleDef->MaleUnemployed);
            if (males_left > females_left && males_left > children_left &&
                (peopleDef->MaleWarehouseWorker || peopleDef->MaleUnemployed))
            {
                if (workshopSpaces > 0 && peopleDef->MaleWarehouseWorker)
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_WORKSHOP, true, false);
                    ret = CThingAICreature::Create(peopleDef->MaleWarehouseWorker, village.GetPos(), 4, init);
                    AddToWorkBuildingList(ret, workBuildings, init.WorkBuilding);
                    --workshopSpaces;
                }
                else
                {
                    #pragma inline_depth(0)
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    #pragma inline_depth()
                    init.EnableCreatureAutoPlacing = true;
                    FABLE_RETAIL_ASSERT(peopleDef->MaleUnemployed);
                    ret = CThingAICreature::Create(peopleDef->MaleUnemployed, village.GetPos(), 4, init);
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    males.push_back(ret);
                ++noMales;
            }
            else if (females_left > children_left && (peopleDef->FemaleWarehouseWorker || peopleDef->FemaleUnemployed))
            {
                if (workshopSpaces > 0 && peopleDef->FemaleWarehouseWorker)
                {
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    init.EnableCreatureAutoPlacing = true;
                    init.WorkBuilding = GetRelevantBuilding(workBuildings, SIM_BUILDING_WORKSHOP, true, false);
                    ret = CThingAICreature::Create(peopleDef->FemaleWarehouseWorker, village.GetPos(), 4, init);
                    AddToWorkBuildingList(ret, workBuildings, init.WorkBuilding);
                    --workshopSpaces;
                }
                else
                {
                    #pragma inline_depth(0)
                    CThingAICreatureInit init(0, 0, false, "", "", true);
                    #pragma inline_depth()
                    init.EnableCreatureAutoPlacing = true;
                    FABLE_RETAIL_ASSERT(peopleDef->FemaleUnemployed);
                    ret = CThingAICreature::Create(peopleDef->FemaleUnemployed, village.GetPos(), 4, init);
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    females.push_back(ret);
                ++noFemales;
            }
            else if (peopleDef->FemaleChild && peopleDef->MaleChild)
            {
                #pragma inline_depth(0)
                CThingAICreatureInit init(0, 0, false, "", "", true);
                #pragma inline_depth()
                init.EnableCreatureAutoPlacing = true;
                init.WorkBuilding = school;
                unsigned long coin = GFRandom(2, CMainGameComponent::Get()->GetWorldSeed());
                if ((!coin || !noGirls) && noBoys > 0)
                {
                    FABLE_RETAIL_ASSERT(peopleDef->FemaleChild);
                    ret = CThingAICreature::Create(peopleDef->FemaleChild, village.GetPos(), 4, init);
                    ret->SetScriptName(CCharString("girl") + GFIntToCharString(noGirls));
                    ++noGirls;
                }
                else
                {
                    FABLE_RETAIL_ASSERT(peopleDef->MaleChild);
                    ret = CThingAICreature::Create(peopleDef->MaleChild, village.GetPos(), 4, init);
                    ret->SetScriptName(CCharString("boy") + GFIntToCharString(noBoys));
                    ++noBoys;
                }
                FABLE_RETAIL_ASSERT(ret != NULL);
                if (ret)
                    children.push_back(ret);
                ++noChildren;
            }
            FABLE_RETAIL_ASSERT(ret != NULL);
            if (ret)
            {
                ret->SetAsAllowedToFollowHero(true);
                ret->FollowHeroThroughTeleporters = true;
                villageTC->AddThingToVillage(*ret);
            }
            --homeSpaces;
        }

        // Sexuality of the new adults (FableWin.pdb pvillager_vector / it: do-while over men, then women, FableWin +0x36BC..+0x3822).
        std::vector<CThingAICreature*>* pvillager_vector = &males;
        do
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 12", -1.0f, false, false);
            if (false) {} else for (std::vector<CThingAICreature*>::iterator it = pvillager_vector->begin(); it != pvillager_vector->end(); ++it)
            {
                if (*it && !(*it)->IsDead() && !(*it)->IsUnderScriptSupervision())
                    (*it)->AutoSetupSexuality(peopleDef->ProbabilityOfHomsexualityPerDialogueEnabledMan);
            }
            pvillager_vector = (pvillager_vector == &males) ? &females : &children;
        } while (pvillager_vector != &children);

        // Make sure the village has a gay man with the right dialogue voice when the def allows one.
        if (peopleDef->ProbabilityOfHomsexualityPerDialogueEnabledMan > 0.0f && villageTC->GetNumberOfGayVillagers() <= 0)
        {
#pragma inline_depth(0)
            std::vector<CThingAICreature*> candidates(males);
#pragma inline_depth()
            std::random_shuffle(candidates.begin(), candidates.end());
            for (std::vector<CThingAICreature*>::iterator c = candidates.begin(); c != candidates.end(); ++c)
            {
                CTCTalk* talk;
                bool canTalk = *c && !(*c)->IsDead() && (*c)->PeekTC((ETCInterfaceType)15, (const CTCTalk**)&talk) &&
                               talk->GetDialogueVoice() == g_CCharString_013bab2c;
                if (canTalk && !(*c)->IsUnderScriptSupervision())
                {
                    (*c)->AutoSetupSexuality(1.0f);
                    break;
                }
            }
        }

        // Adults whose work building is also a free home live there (FableWin.pdb it / next_it, assigned_to_work_home, pwork_building,
        // homes_it, sim_building_def; FableWin +0x3A86..+0x3E84).
        pvillager_vector = &males;
        do
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 13", -1.0f, false, false);
            if (false) {} else for (std::vector<CThingAICreature*>::iterator it = pvillager_vector->begin(), next_it = it;
                 it != pvillager_vector->end(); it = next_it)
            {
                bool assigned_to_work_home = false;
                CThingBuilding* pwork_building = (*it)->GetWorkBuilding();
                if (homeBuildings.find(pwork_building) != homeBuildings.end())
                {
                    if (false) {} else for (std::vector<CThingBuilding*>::iterator homes_it = houses.begin(); homes_it != houses.end(); ++homes_it)
                    {
                        if (*homes_it == pwork_building)
                        {
                            (*it)->SetHomeBuilding(pwork_building);
                            homeBuildings[pwork_building].push_back(*it);
                            CDefPointer<const CSimBuildingDef> sim_building_def = pwork_building->PeekPSimDefinition();
                            if (homeBuildings[pwork_building].size() == sim_building_def->LiveSpaces)
                                houses.erase(homes_it);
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
            pvillager_vector = (pvillager_vector == &males) ? &females : &children;
        } while (pvillager_vector != &children);

        // Shuffle, then fill the largest houses first: a woman, a man, a child at a time.
        RandFunc rand;
        rand.Seed = CMainGameComponent::Get()->GetWorldSeed();
        std::random_shuffle(houses.begin(), houses.end(), rand);
        std::random_shuffle(males.begin(), males.end(), rand);
        std::random_shuffle(females.begin(), females.end(), rand);
        std::random_shuffle(children.begin(), children.end(), rand);
        CIsHouseLargerThan larger;
        std::sort(houses.begin(), houses.end(), larger);
        for (std::vector<CThingBuilding*>::iterator h = houses.begin(); h != houses.end(); ++h)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 14", -1.0f, false, false);
            long freeSpaces = 0;
            if ((*h)->PeekPSimDefinition().Get())
                freeSpaces = (*h)->PeekPSimDefinition()->LiveSpaces;
            freeSpaces -= (long)homeBuildings[*h].size();
            if (freeSpaces)
            while ((females.size() || males.size() || children.size()) && freeSpaces)
            {
                if (females.size())
                {
                    CThingAICreature* female = females.back();
#pragma inline_depth(0)
                    female->SetHomeBuilding(*h);
#pragma inline_depth()
                    homeBuildings[*h].push_back(females.back());
                    females.pop_back();
                    --freeSpaces;
                }
                if (!freeSpaces)
                    break;
                if (males.size())
                {
                    CThingAICreature* male = males.back();
#pragma inline_depth(0)
                    male->SetHomeBuilding(*h);
#pragma inline_depth()
                    homeBuildings[*h].push_back(males.back());
                    males.pop_back();
                    --freeSpaces;
                }
                if (!freeSpaces)
                    break;
                if (children.size())
                {
                    CThingAICreature* child = children.back();
#pragma inline_depth(0)
                    child->SetHomeBuilding(*h);
#pragma inline_depth()
                    homeBuildings[*h].push_back(children.back());
                    children.pop_back();
                    --freeSpaces;
                }
                if (!freeSpaces)
                    break;
            }
        }

        // Whoever is left goes to the most suitable house.
        for (unsigned long i = 0; i < males.size(); ++i)
        {
            if (i >= females.size() || i >= children.size())
                break;
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 15", -1.0f, false, false);
            AddToRelevantBuilding(females[i], homeBuildings, houses, &Component.PeekDefinitionManager(), World);
            if (i < males.size())
                AddToRelevantBuilding(males[i], homeBuildings, houses, &Component.PeekDefinitionManager(), World);
            AddToRelevantBuilding(children[i], homeBuildings, houses, &Component.PeekDefinitionManager(), World);
        }

        // Marry the single adults of each home and make them the parents of its children.
        for (CBuildingCreatureMap::iterator home = homeBuildings.begin(); home != homeBuildings.end(); ++home)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 16", -1.0f, false, false);
            CThingAICreature* singleMale = 0;
            CThingAICreature* singleFemale = 0;
            CThingAICreature* father = 0;
            CThingAICreature* mother = 0;
            std::list<CThingAICreature*>::iterator cend = home->second.end();
            for (std::list<CThingAICreature*>::iterator c = home->second.begin(); c != cend; ++c)
            {
                CThingAICreature* creature = *c;
                if (!creature || creature->GetCreatureType() != HUMAN_ADULT)
                    continue;
                if (creature->GetSex() == SEX_MALE && !creature->GetSpouseCreature())
                {
                    if (singleFemale)
                    {
                        singleFemale->SetSpouseCreature(creature);
                        creature->SetSpouseCreature(singleFemale);
                        mother = singleFemale;
                        father = creature;
                        singleFemale = 0;
                    }
                    else
                        singleMale = creature;
                }
                else if (creature->GetSex() == SEX_FEMALE && !creature->GetSpouseCreature())
                {
                    if (singleMale)
                    {
                        singleMale->SetSpouseCreature(creature);
                        creature->SetSpouseCreature(singleMale);
                        father = singleMale;
                        mother = creature;
                        singleMale = 0;
                    }
                    else
                        singleFemale = creature;
                }
            }
            if (mother || father)
            {
                std::list<CThingAICreature*>::iterator cend = home->second.end();
                for (std::list<CThingAICreature*>::iterator c = home->second.begin(); c != cend; ++c)
                {
                    CThingAICreature* creature = *c;
                    if (creature && creature->GetCreatureType() == HUMAN_CHILD &&
                        !creature->GetFatherCreature() && !creature->GetMotherCreature())
                    {
                        if (father)
                            creature->SetFatherCreature(father);
                        if (mother)
                            creature->SetMotherCreature(mother);
                    }
                }
            }
        }

        // Guards.
        if (peopleDef->Guard && noGuards > 0)
        {
            for (long n = noGuards; n; --n)
            {
                NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 17", -1.0f, false, false);
                CThingAICreatureInit init(0, 0, false, "", "", true);
                init.EnableCreatureAutoPlacing = true;
                FABLE_RETAIL_ASSERT(peopleDef->Guard);
                CThingAICreature* guard = CThingAICreature::Create(peopleDef->Guard, village.GetPos(), 4, init);
                if (guard && !guard->IsDead())
                {
                    guard->SetAsAllowedToFollowHero(true);
                    guard->FollowHeroThroughTeleporters = true;
                    villageTC->AddThingToVillage(*guard);
                }
            }
        }

        // Ghosts.
        if ((peopleDef->MaleGhost || peopleDef->FemaleGhost) && noGhosts > 0)
        {
            for (long n = noGhosts; n; --n)
            {
                NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 17.5", -1.0f, false, false);
                CThingAICreatureInit init(0, 0, false, "", "", true);
                init.EnableCreatureAutoPlacing = true;
                long ghostDef;
                if (peopleDef->MaleGhost && (!peopleDef->FemaleGhost || !(GFRandom(2, CMainGameComponent::Get()->GetWorldSeed()))))
                    ghostDef = peopleDef->MaleGhost;
                else
                    ghostDef = peopleDef->FemaleGhost;
                CThingAICreature* ghost = CThingAICreature::Create(ghostDef, village.GetPos(), 4, init);
                if (ghost && !ghost->IsDead())
                {
                    ghost->SetAsAllowedToFollowHero(true);
                    ghost->FollowHeroThroughTeleporters = true;
                    villageTC->AddThingToVillage(*ghost);
                }
            }
        }

        // Dummy villagers for the initially empty houses: they stand in until the house is bought.
        for (std::vector<CThingBuilding*>::iterator e = emptyHouses.begin(); e != emptyHouses.end(); ++e)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 18", -1.0f, false, false);
            CThingBuilding* house = *e;
            CDefPointer<const CSimBuildingDef> simDef = house->PeekPSimDefinition();
            if (!simDef.IsNull() && (simDef->Property & SIM_BUILDING_HOME) && simDef->LiveSpaces)
            {
                float desiredMales = maleWeight * total_people;
                float desiredFemales = femaleWeight * total_people;
                float desiredChildren = total_people * childWeight;
                FABLE_RETAIL_ASSERT((simDef->Property & SIM_BUILDING_WORKPLACE) == 0);
                for (long n = simDef->LiveSpaces; n; --n)
                {
                    float maleShortfall = desiredMales - noMales;
                    float femaleShortfall = desiredFemales - noFemales;
                    float childShortfall = desiredChildren - noChildren;
                    if (maleWeight == 0.0f)
                        maleShortfall = -1000.0f;
                    if (femaleWeight == 0.0f)
                        femaleShortfall = -1000.0f;
                    if (childWeight == 0.0f)
                        childShortfall = -1000.0f;
                    CThing* dummy = CTCDNone::Create(World.PeekDefinitionManager().GetDefGlobalIndexFromName("DUMMY_VILLAGER"), village.GetPos(), false);
                    CTCDummyVillager* dummyTC = 0;
                    dummy->GetTC((ETCInterfaceType)214, &dummyTC);
                    if (maleShortfall > femaleShortfall && maleShortfall > childShortfall)
                    {
                        if (workshopSpaces > 0 && peopleDef->MaleWarehouseWorker)
                        {
                            dummyTC->SetupFromData(peopleDef->MaleWarehouseWorker, house,
                                                   GetRelevantBuilding(workBuildings, SIM_BUILDING_WORKSHOP, true, false), false);
                            --workshopSpaces;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(peopleDef->MaleUnemployed);
                            dummyTC->SetupFromData(peopleDef->MaleUnemployed, house, 0, false);
                        }
                        ++noMales;
                    }
                    else if (femaleShortfall > childShortfall)
                    {
                        if (workshopSpaces > 0 && peopleDef->FemaleWarehouseWorker)
                        {
                            dummyTC->SetupFromData(peopleDef->FemaleWarehouseWorker, house,
                                                   GetRelevantBuilding(workBuildings, SIM_BUILDING_WORKSHOP, true, false), false);
                            --workshopSpaces;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(peopleDef->FemaleUnemployed);
                            dummyTC->SetupFromData(peopleDef->FemaleUnemployed, house, 0, false);
                        }
                        ++noFemales;
                    }
                    else
                    {
                        if ((!(GFRandom(2, CMainGameComponent::Get()->GetWorldSeed())) || !noGirls) && noBoys > 0)
                        {
                            FABLE_RETAIL_ASSERT(peopleDef->FemaleChild);
                            dummyTC->SetupFromData(peopleDef->FemaleChild, house, school, false);
                            ++noGirls;
                        }
                        else
                        {
                            FABLE_RETAIL_ASSERT(peopleDef->MaleChild);
                            dummyTC->SetupFromData(peopleDef->MaleChild, house, school, false);
                            ++noBoys;
                        }
                        ++noChildren;
                    }
                    CTCOwnedEntity* owned = 0;
                    dummy->GetTC((ETCInterfaceType)51, &owned);
                    owned->SetPOwner(house);
                    villageTC->AddThingToVillage(*dummy);
                }
            }
        }

        // Every villager that was here before gets a dummy villager that can recreate it.
        for (std::list<CIntelligentPointer<CThingAICreature> >::iterator v = villageTC->VillagePeople.begin();
             v != villageTC->VillagePeople.end(); ++v)
        {
            NProgressDisplay::DisplayProgress("PopulateRegionWithVillagers 19", -1.0f, false, false);
            CThingAICreature* villager = v->Get();
            if (villager && !villager->IsDead() &&
                std::find(originalVillagers.begin(), originalVillagers.end(), villager) == originalVillagers.end())
            {
                CThing* dummy = CTCDNone::Create(World.PeekDefinitionManager().GetDefGlobalIndexFromName("DUMMY_VILLAGER"), village.GetPos(), false);
                CTCDummyVillager* dummyTC = 0;
                dummy->GetTC((ETCInterfaceType)214, &dummyTC);
                dummyTC->SetupFromVillager(*villager, false);
                villageTC->AddThingToVillage(*dummy);
            }
        }
    }
}
