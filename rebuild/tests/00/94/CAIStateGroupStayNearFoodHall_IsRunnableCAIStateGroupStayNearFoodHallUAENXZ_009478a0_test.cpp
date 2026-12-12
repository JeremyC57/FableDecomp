// Test for 0x009478A0 CAIStateGroup_StayNearFoodHall::IsRunnable (C32X test; Codex's test included a fixture.h that is not in the
// return). FABLE_TEST_LINK_SUBJECT: the row source is not compiled here; IsRunnable is declared by the shared header and the test
// links with the row object, which also carries the inlined GetCreature / GetTC / GFWorld2DDistanceSmallerThan chain and the
// CIntelligentPointer<CThingBuilding> members it emits. The test supplies the out-of-line callees as recording fixtures:
// CBaseIntelligentPointer (0x00A01B10 / 0x00A01C10 / 0x00A01B50 / 0x00A01B90), the mutable converting constructor of
// CIntelligentPointer<const CThingBuilding> (0x00947810), IsMealTime (0x00947840), CTCVillageMember::GetPVillage,
// CTCVillage::GetNearestBuildingWithProperty, CThing::GetPos and CThingAICreature::GetGatherPosInBuilding.
// Objects are raw buffers laid out as the row reads them: the state group (0x28 bytes: PBrain +0x04, GatherPos +0x14, PFoodHall
// +0x20), the brain (Creature +0x18) and the creature (UsingComponents bitset +0x20, Components begin / end +0x44 / +0x48).
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_FOOD_HALL_GATHER
#define FABLE_RETAIL_CTCVILLAGE_TAVERN
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fable_string.h"
#include "engine/ESimBuildingProperty.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_StayNearFoodHall.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/GFWorldDistance.h"

static unsigned checks;
static void require(bool ok, int line) {
    if (!ok) { printf("failed at check %u (line %d)\n", checks, line); exit(1); }
    ++checks;
}
#define REQUIRE(x) require((x), __LINE__)

// ---- scenario state the fixtures read and record
static unsigned char g_group[0x28], g_brain[0x40], g_creature[0x80];
static unsigned char g_member[0x40], g_village[0x40], g_building[0x200];
static CTCVillage* g_ret_village;
static CThingBuilding* g_ret_building;
static bool g_meal;
static C3DVector g_pos, g_gather;
static unsigned g_pvillage_calls, g_meal_calls, g_nearest_calls, g_gather_calls, g_pos_calls, g_live_pointers;

static CThingAICreature* creature() { return reinterpret_cast<CThingAICreature*>(g_creature); }
static CAIStateGroup_StayNearFoodHall* group() { return reinterpret_cast<CAIStateGroup_StayNearFoodHall*>(g_group); }
static CBaseObject** food_hall_item() { return reinterpret_cast<CBaseObject**>(g_group + 0x24); }   // PFoodHall.PData

CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++g_live_pointers; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live_pointers; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }

template<> template<> CIntelligentPointer<const CThingBuilding>::CIntelligentPointer(CIntelligentPointer<CThingBuilding>& other)
{
    SetPItem(other.GetPItem());
}

bool CAIStateGroup_StayNearFoodHall::IsMealTime() const
{
    REQUIRE(this == group());
    REQUIRE(PFoodHall.Get() == 0);          // IsRunnable clears PFoodHall before the meal check
    ++g_meal_calls;
    return g_meal;
}

CTCVillage* CTCVillageMember::GetPVillage() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_member);
    ++g_pvillage_calls;
    return g_ret_village;
}

const C3DVector& CThing::GetPos() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_creature);
    ++g_pos_calls;
    return g_pos;
}

CThingBuilding* CTCVillage::GetNearestBuildingWithProperty(const C3DVector& pos, ESimBuildingProperty property)
{
    REQUIRE(this == g_ret_village);
    REQUIRE(&pos == &g_pos);
    REQUIRE(property == SIM_BUILDING_PROPERTY_FOOD_HALL);
    ++g_nearest_calls;
    return g_ret_building;
}

C3DVector CThingAICreature::GetGatherPosInBuilding(CIntelligentPointer<const CThingBuilding> building) const
{
    REQUIRE(this == creature());
    REQUIRE(building.Get() == g_ret_building);
    ++g_gather_calls;
    return g_gather;
}

struct Entry { int key; void* value; };

int main()
{
    FABLE_STATIC_ASSERT_AT(1, sizeof(CAIStateGroup_StayNearFoodHall) == 0x28);
    FABLE_STATIC_ASSERT_AT(2, sizeof(CAIStateGroupBase) == 0x14);
    Entry entries[3];
    const float dxy[][2] = { {0, 0}, {14.99f, 0}, {15, 0}, {15.01f, 0}, {0, -15}, {9, 12}, {9, 11.99f}, {-9, -12.01f}, {10.6f, 10.6f},
                             {-10.7f, 10.7f}, {100, -3}, {3, 0.5f} };
    unsigned runs = 0, runnable = 0;
    for (unsigned mode = 0; mode < 4 * 2 * 2 * 2; ++mode) for (unsigned d = 0; d < sizeof(dxy) / sizeof(dxy[0]); ++d) {
        // 0: no TCI_VILLAGE_MEMBER presence bit; 3..5: bit set and the entry present alone, after a smaller key, between two keys.
        // (A set bit always has its entry: the inlined GetTC trusts the bit and does not test for a missing one, as retail.)
        static const unsigned tc_modes[4] = { 0, 3, 4, 5 };
        const unsigned tc_mode = tc_modes[mode % 4];
        const bool has_village = (mode / 4) % 2 != 0, meal = (mode / 8) % 2 != 0, has_building = (mode / 16) % 2 != 0;
        memset(g_group, 0xcd, sizeof g_group); memset(g_brain, 0, sizeof g_brain); memset(g_creature, 0, sizeof g_creature);
        *reinterpret_cast<void**>(g_group + 4) = g_brain;
        *reinterpret_cast<void**>(g_brain + 0x18) = g_creature;
        CBaseObject* const stale = reinterpret_cast<CBaseObject*>(g_building + 0x100);
        *food_hall_item() = stale;
        const C3DVector old_gather(-1.0f, -2.0f, -3.0f);
        memcpy(g_group + 0x14, &old_gather, sizeof old_gather);
        const int key = TCI_VILLAGE_MEMBER;
        if (tc_mode != 0) g_creature[0x20 + key / 8] |= (unsigned char)(1u << (key % 8));
        int n = 0;
        if (tc_mode >= 3) {
            if (tc_mode >= 4) { entries[n].key = key - 2; entries[n++].value = g_village; }
            entries[n].key = key; entries[n++].value = g_member;
            if (tc_mode == 5) { entries[n].key = key + 5; entries[n++].value = g_village; }
        }
        *reinterpret_cast<Entry**>(g_creature + 0x44) = entries;
        *reinterpret_cast<Entry**>(g_creature + 0x48) = entries + n;
        *reinterpret_cast<Entry**>(g_creature + 0x4c) = entries + 3;
        g_ret_village = has_village ? reinterpret_cast<CTCVillage*>(g_village) : 0;
        g_ret_building = has_building ? reinterpret_cast<CThingBuilding*>(g_building) : 0;
        g_meal = meal;
        g_pos = C3DVector(37.0f + d, -12.0f, (mode & 1) ? 5000.0f : 0.0f);
        g_gather = C3DVector(g_pos.X + dxy[d][0], g_pos.Y + dxy[d][1], (mode & 1) ? -4000.0f : 3.0f);
        g_pvillage_calls = g_meal_calls = g_nearest_calls = g_gather_calls = g_pos_calls = 0;
        const unsigned live_before = g_live_pointers;

        const bool got = group()->CAIStateGroup_StayNearFoodHall::IsRunnable();

        const bool found = tc_mode >= 3;
        const bool searched = found && has_village && meal;
        const bool gathered = searched && has_building;
        const float ddx = g_pos.X - g_gather.X, ddy = g_pos.Y - g_gather.Y;
        const bool want = gathered && !(ddx * ddx + ddy * ddy < 15.0f * 15.0f);
        REQUIRE(got == want);
        REQUIRE(g_pvillage_calls == (found ? 1u : 0u));
        REQUIRE(g_meal_calls == (found && has_village ? 1u : 0u));
        REQUIRE(g_nearest_calls == (searched ? 1u : 0u));
        REQUIRE(g_gather_calls == (gathered ? 1u : 0u));
        REQUIRE(*food_hall_item() == (searched && has_building ? static_cast<CBaseObject*>(g_ret_building) : 0));
        const C3DVector& gather = *reinterpret_cast<const C3DVector*>(g_group + 0x14);
        const C3DVector& gather_want = gathered ? g_gather : old_gather;
        REQUIRE(gather.X == gather_want.X && gather.Y == gather_want.Y && gather.Z == gather_want.Z);
        REQUIRE(g_live_pointers == live_before);    // every temporary intelligent pointer destroyed
        ++runs; runnable += got;
    }
    printf("%u runs (%u runnable), %u checks\n009478a0_TEST PASS\n", runs, runnable, checks);
    return 0;
}