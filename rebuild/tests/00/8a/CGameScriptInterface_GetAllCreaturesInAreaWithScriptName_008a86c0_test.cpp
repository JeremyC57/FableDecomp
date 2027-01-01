// Behaviour test for CGameScriptInterface::GetAllCreaturesInAreaWithScriptName (0x008A86C0), on the row's own object: it holds the function and both searches
// (0x008AD710 for an empty name, 0x008AD950 with the name filter). 400 runs with 40 things in the cells of three maps, two layers each: the box around the
// position, each thing once and in the order of the cells, the type mask of an AI creature, the name filter with its string copy, the counters of the search,
// the script things behind those that are in the vector already, and their reference counts. The classes come from the same headers as in the row.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_C2DBOXI_EXTEND
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include <stddef.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CWorld.h"                             // PThingSearchTools_ptr (scoped_ptr<CThingSearchTools>) +0x20
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
namespace std {
// STLport 4.6 vector<CScriptThing> (12-byte elements): the members and the two out-of-line instantiations this row calls.
template <> class vector<CScriptThing, allocator<CScriptThing> > {
public:
    CScriptThing* _M_start;
    CScriptThing* _M_finish;
    CScriptThing* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    void reserve(unsigned int n);                       // 0x008ACD30
    void push_back(const CScriptThing& x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) CScriptThing(x);
            ++_M_finish;
        }
        else
            _M_insert_overflow(_M_finish, x, __false_type(), 1, true);
    }
protected:
    void _M_insert_overflow(CScriptThing* position, const CScriptThing& x, const __false_type&,
                            unsigned int fill_len, bool atend);   // 0x008AD5F0
};
}
#include "engine/CGameScriptInterface.h"               // FABLE_RETAIL_NSCRIPT: World +0x04 and the GetAll* slots

// ---- CScriptThing's class table needs these; nothing calls them
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
bool CScriptThing::IsAlive() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
const C3DVector& CScriptThing::GetPos() const { abort(); }

// ---- the functions that the object calls
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
static int g_copies, g_stringDtors, g_compares, g_fail, g_reserves, g_overflows, g_filterCalls; static unsigned long g_reserveArg;
static void Check(bool ok, int line) { if (!ok && !g_fail) { g_fail = 1; printf("008a86c0 FAIL line %d\n", line); } }
#define CHECK(x) Check((x), __LINE__)
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; ++g_copies; }
CCharString::~CCharString() { ++g_stringDtors; }
template <> bool CBasicString<char>::operator==(const char* text) const { ++g_compares; return strcmp(*(const char* const*)this, text) == 0; }
const int kThings = 40, kMaps = 3, kSide = 64;
static char g_thing[kThings][sizeof(CThingAICreature)]; static long g_imp[kThings]; static CCPPointerInfo* g_info[kThings]; static long g_infoRoom[kThings][3];
static CThing* Thing(int i) { return reinterpret_cast<CThing*>(g_thing[i]); }
static int IndexOf(const void* p) { int i = ((const char*)p - g_thing[0]) / (int)sizeof(g_thing[0]); CHECK(i >= 0 && i < kThings && p == g_thing[i]); return i; }
static const void* g_names[kThings];
CScriptThing CThing::GetScriptThing() const
{
    int i = IndexOf(this); CScriptThing r; ((long*)&r)[1] = (long)&g_imp[i]; ((long*)&r)[2] = (long)g_infoRoom[i]; ++g_infoRoom[i][0]; return r;
}
bool CThingFilter_HasScriptName::operator()(const CThing& thing) const { ++g_filterCalls; return g_names[IndexOf(&thing)] == *(void* const*)this; }
void std::vector<CScriptThing>::reserve(unsigned int n)
{
    ++g_reserves; g_reserveArg = n; if (n <= (unsigned int)(_M_end_of_storage - _M_start)) return;
    unsigned int have = size(); CScriptThing* p = (CScriptThing*)malloc(n * 12); memcpy(p, _M_start, have * 12); free(_M_start); _M_start = p; _M_finish = p + have; _M_end_of_storage = p + n;
}
void std::vector<CScriptThing>::_M_insert_overflow(CScriptThing* position, const CScriptThing& x, const __false_type&, unsigned int fill_len, bool atend)
{
    ++g_overflows; CHECK(position == _M_finish && fill_len == 1 && atend && _M_finish == _M_end_of_storage);
    unsigned int have = size(); CScriptThing* p = (CScriptThing*)malloc((have * 2 + 1) * 12); memcpy(p, _M_start, have * 12); free(_M_start);
    new (p + have) CScriptThing(x); _M_start = p; _M_finish = p + have + 1; _M_end_of_storage = p + have * 2 + 1;
}
// the map search: three maps with two layers of cells, and things that stand in one or more cells
unsigned long CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned, CThingSearchTools::SearchID;
namespace NThingMap { long MaxLayers; extern const CLayerInfo LayerInfo[2] = { { 16, 2 }, { 64, 4 } }; }
static const long kShift[2] = { 2, 4 };
static NThingMap::CMapwhoLevelInfo g_level[kMaps][2]; static NThingMap::CThingMapCell g_cells[kMaps][2][kSide * kSide]; static long g_cellVec[kMaps][2][3], g_mapRoom[kMaps][13];
static NThingMap::CThingMap* g_give[kMaps]; static int g_gives, g_lookups; static C2DBoxI g_asked; static long g_offset[kMaps][2];
struct SPlace { int map, layer; long x, y; int thing; NThingMap::CMapwhoNode node; }; static SPlace g_place[200]; static int g_places; static char g_who[kThings][sizeof(CTCMapwho)];
static bool Same(const C2DBoxI& a, const C2DBoxI& b) { return a.TLX == b.TLX && a.TLY == b.TLY && a.BRX == b.BRX && a.BRY == b.BRY; }
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& area, std::vector<NThingMap::CThingMap*>& maps) const
{
    ++g_lookups; g_asked = area; CHECK(maps.empty() && &maps == &AreaMaps);
    for (int i = 0; i < g_gives; ++i) maps.push_back(g_give[i]);
}
static C2DBoxI Local(int m, const C2DBoxI& a)
{
    long side = kSide << kShift[0]; C2DBoxI r; r.TLX = a.TLX - g_offset[m][0]; r.TLY = a.TLY - g_offset[m][1]; r.BRX = a.BRX - g_offset[m][0]; r.BRY = a.BRY - g_offset[m][1];
    if (r.TLX < 0) r.TLX = 0; if (r.TLY < 0) r.TLY = 0; if (r.TLX > side) r.TLX = side; if (r.TLY > side) r.TLY = side; if (r.BRX > side) r.BRX = side; if (r.BRY > side) r.BRY = side; if (r.BRX < r.TLX) r.BRX = r.TLX; if (r.BRY < r.TLY) r.BRY = r.TLY; return r;
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map, const C2DBoxI& area) const
{
    CHECK(Same(area, g_asked)); return Local(((long*)&map - g_mapRoom[0]) / 13, area);
}
static unsigned g_seed = 12345; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }
static void Put(SPlace& p)
{
    NThingMap::CThingMapCell& c = g_cells[p.map][p.layer][p.y * (kSide >> (p.layer * 2)) + p.x];
    p.node.PMapwho = (CTCMapwho*)g_who[p.thing]; p.node.PNext = 0; NThingMap::CMapwhoNode** q = &c.PFirstNode; while (*q) q = &(*q)->PNext; *q = &p.node;
}
int main()
{
    NThingMap::MaxLayers = 2;
    static char gsiRoom[sizeof(CGameScriptInterface)], worldRoom[sizeof(CWorld)], toolsRoom[sizeof(CThingSearchTools)];
    CGameScriptInterface* gsi = (CGameScriptInterface*)gsiRoom; CWorld* world = (CWorld*)worldRoom; gsi->World = world;
    *(void**)&world->PThingSearchTools_ptr = toolsRoom;
    static const char* const text[4] = { "", "GUARD", "TRADER", "NOBODY" }; static long data[4][4]; void* names[5] = { 0, 0, 0, 0, 0 };
    for (int t = 0; t < 4; ++t) { data[t][0] = (long)text[t]; names[t + 1] = data[t]; }      // names[0]: a string without data
    long total = 0, empties = 0;
    for (int run = 0; run < 400 && !g_fail; ++run) {
        memset(g_thing, 0, sizeof(g_thing)); memset(g_cells, 0, sizeof(g_cells)); memset(g_who, 0, sizeof(g_who)); g_places = 0;
        unsigned long id = CThingSearchTools::SearchID = Random(1000) + 1;
        for (int i = 0; i < kThings; ++i) {
            static const unsigned long flags[6] = { 0x1f, 0x1f, 0xff, 0x0f, 0x1e, 0x21f }; *(unsigned long*)(g_thing[i] + 0x6c) = flags[Random(6)]; g_names[i] = names[2 + Random(2)];
            CTCMapwho* w = (CTCMapwho*)g_who[i]; *(CThing**)(g_who[i] + 4) = Thing(i); w->SetSearchID(id - Random(2)); g_infoRoom[i][0] = 1;
            for (int n = 1 + Random(4), m = Random(kMaps), l = Random(2); n--; ) { SPlace& p = g_place[g_places++]; p.map = m; p.layer = l; p.thing = i; long s = kSide >> (l * 2); p.x = Random(s); p.y = Random(s); Put(p); }
        }
        g_gives = Random(kMaps + 1); int first = Random(kMaps);
        for (int m = 0; m < kMaps; ++m) {
            g_offset[m][0] = m * 200 - 200; g_offset[m][1] = Random(100) - 50; g_give[m] = (NThingMap::CThingMap*)g_mapRoom[(first + m) % kMaps];
            for (int l = 0; l < 2; ++l) { g_level[m][l].Extents.X = g_level[m][l].Extents.Y = kSide >> (l * 2); g_cellVec[m][l][0] = (long)g_cells[m][l]; g_cellVec[m][l][1] = g_cellVec[m][l][2] = (long)(g_cells[m][l] + kSide * kSide); }
            g_mapRoom[m][1] = (long)g_level[m]; g_mapRoom[m][2] = g_mapRoom[m][3] = (long)(g_level[m] + 2); g_mapRoom[m][5] = (long)g_cellVec[m]; g_mapRoom[m][6] = g_mapRoom[m][7] = (long)(g_cellVec[m] + 2);
        }
        C3DVector pos; pos.X = (float)(Random(600) - 200) + (float)Random(100) / 100.0f; pos.Y = (float)(Random(300) - 50) - (float)Random(100) / 100.0f; pos.Z = 5.0f;
        float radius = run % 7 ? (float)Random(150) + 0.75f : 0.5f; long r = (long)radius, x = (long)pos.X, y = (long)pos.Y;
        C2DBoxI want; want.TLX = x - r; want.TLY = y - r; want.BRX = x + r; want.BRY = y + r;
        int named = run % 5; void* name = names[named]; bool all = named < 2;
        // what the search must give: each thing once, where its first node in the order map, layer, row, column, list stands inside the box
        int expect[kThings], count = 0, asked = 0; bool seen[kThings]; memset(seen, 0, sizeof(seen));
        for (int g = 0; g < g_gives; ++g) { int m = (first + g) % kMaps; C2DBoxI b = Local(m, want);
            for (int l = 0; l < 2; ++l) { long s = kShift[l], x0 = b.TLX >> s, y0 = b.TLY >> s, x1 = (b.BRX + (1 << s) - 1) >> s, y1 = (b.BRY + (1 << s) - 1) >> s;
                for (long cy = y0; cy < y1; ++cy) for (long cx = x0; cx < x1; ++cx) for (int p = 0; p < g_places; ++p) { const SPlace& q = g_place[p];
                    if (q.map != m || q.layer != l || q.x != cx || q.y != cy || seen[q.thing] || ((CTCMapwho*)g_who[q.thing])->GetSearchID() > id) continue;
                    seen[q.thing] = true; if ((Thing(q.thing)->GetTypeFlags() & 0x1f) != 0x1f) continue; if (!all) { ++asked; if (g_names[q.thing] != name) continue; } expect[count++] = q.thing; } } }
        std::vector<CScriptThing> out; memset(&out, 0, sizeof(out)); int before = Random(3);
        out._M_start = out._M_finish = (CScriptThing*)malloc(3 * 12); out._M_end_of_storage = out._M_start + before; for (int b = 0; b < before; ++b) { new (out._M_finish) CScriptThing(Thing(b)->GetScriptThing()); ++out._M_finish; }
        g_copies = g_stringDtors = g_compares = g_reserves = g_overflows = g_filterCalls = g_lookups = 0; CThingSearchTools::NoLookups = run; CThingSearchTools::NoThingsScanned = 77;
        long got = gsi->CGameScriptInterface::GetAllCreaturesInAreaWithScriptName(*(CCharString*)&name, pos, radius, out);
        CHECK(Same(g_asked, want) && g_lookups == 1); CHECK(CThingSearchTools::NoLookups == (unsigned long)run + 1 && CThingSearchTools::NoThingsScanned == 0 && CThingSearchTools::SearchID == id + 1);
        CHECK(g_compares == (name ? 1 : 0) && g_copies == (all ? 0 : 1) && g_stringDtors == g_copies && g_filterCalls == asked);
        CHECK(((long*)toolsRoom)[3] == ((long*)toolsRoom)[4]);
        CHECK(got == (count ? before + count : 0) && (int)out.size() == before + count && g_reserves == (count ? 1 : 0) && (!count || g_reserveArg == (unsigned long)count));
        for (int e = 0; e < count && !g_fail; ++e) { long* s = (long*)&out._M_start[before + e]; CHECK(s[1] == (long)&g_imp[expect[e]] && s[2] == (long)g_infoRoom[expect[e]]); }
        for (int i2 = 0; i2 < kThings; ++i2) { int refs = 1; for (int o = 0; o < (int)out.size(); ++o) refs += ((long*)&out._M_start[o])[2] == (long)g_infoRoom[i2]; CHECK(g_infoRoom[i2][0] == refs); }
        for (int p2 = 0; p2 < g_places; ++p2) if (seen[g_place[p2].thing]) CHECK(((CTCMapwho*)g_who[g_place[p2].thing])->GetSearchID() == id + 1);
        total += count; empties += count == 0; free(out._M_start);
    }
    CHECK(total > 500 && empties > 20 && empties < 300);
    if (g_fail) return 1;
    printf("008a86c0_TEST PASS\n"); return 0;
}
