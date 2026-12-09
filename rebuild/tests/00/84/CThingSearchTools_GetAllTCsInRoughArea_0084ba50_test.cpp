// 0084ba50 behaviour test: CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing, CFilter_Bind2<CThingFilter_IsPerceivingThing,
// CThingFilter_IsNot>, vector<CTCPerceiveThing*> > (the engine/CThingSearchTools.h TCSINROUGHAREA_EGOD body on host stand-ins).
// Stand-ins: one thing map whose local area is the world area minus its origin, two layers (scale shift 0 and 1), cells of singly
// linked mapwho nodes, a search id per mapwho, a parent thing per mapwho (may be null), an optional perceive component per thing;
// the perceiving filter compares the component's perceived thing, the not filter excludes one thing. Expected results are listed
// by hand from the fixture. C++03; VC7.1 /Od.
#include <stdio.h>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)
struct Box { long TLX, TLY, BRX, BRY; long GetWidth() const { return BRX - TLX; } long GetHeight() const { return BRY - TLY; } };
struct Thing;
struct Perceive { const Thing* Perceived; int Id; };
struct Thing { Perceive* TC; int Id; bool GetTC(Perceive** out) const { if (!TC) return false; *out = TC; return true; } };
struct Mapwho { unsigned long SearchID; Thing* Parent; };
struct Node { Mapwho* PMapwho; Node* PNext; };
struct Cell { Node* PFirstNode; };
static const long W = 8, H = 8, MaxLayers = 2;
static const long ScaleShift[MaxLayers] = { 0, 1 };
struct ThingMap { long OX, OY; Cell Cells[MaxLayers][H][W]; };
struct IsPerceivingThing { const Thing* PerceivedThing; bool operator()(const Thing& t) const { return t.TC->Perceived == PerceivedThing; } };
struct IsNot { const Thing* Excluded; bool operator()(const Thing& t) const { return &t != Excluded; } };
struct Bind2 { const IsPerceivingThing* F1; const IsNot* F2; bool operator()(const Thing& t) const { return (*F1)(t) && (*F2)(t); } };
struct Tools {
    std::vector<ThingMap*> All, AreaMaps;
    unsigned long NoLookups, NoThingsScanned, SearchID;
    void GetAllThingMapsInArea(const Box&, std::vector<ThingMap*>& out) const { out = All; }
    Box ClipAndConvert(const ThingMap& m, const Box& a) const {
        Box r = { a.TLX - m.OX, a.TLY - m.OY, a.BRX - m.OX, a.BRY - m.OY };
        if (r.TLX < 0) r.TLX = 0; if (r.TLY < 0) r.TLY = 0; if (r.BRX > W) r.BRX = W; if (r.BRY > H) r.BRY = H;
        return r;
    }
    Box GetMapwhoArea(long layer, const Box& area) const {
        Box c; long s = ScaleShift[layer];
        c.TLX = area.TLX >> s; c.TLY = area.TLY >> s; c.BRX = ((area.BRX - 1) >> s) + 1; c.BRY = ((area.BRY - 1) >> s) + 1;
        return c;
    }
    void GetAllTCsInRoughArea(const Box& area, const Bind2& filter_func, std::vector<Perceive*>& tcs) {
        GetAllThingMapsInArea(area, AreaMaps);
        ++NoLookups; NoThingsScanned = 0; ++SearchID;
        for (std::vector<ThingMap*>::const_iterator it = AreaMaps.begin(); it != AreaMaps.end(); ++it) {
            ThingMap& m = **it;
            Box local = ClipAndConvert(m, area);
            for (long c1 = 0; c1 < MaxLayers; ++c1) {
                Box clipped = GetMapwhoArea(c1, local);
                if (clipped.GetWidth() == 0 || clipped.GetHeight() == 0) continue;
                for (long cy = clipped.TLY; cy < clipped.BRY; ++cy) {
                    const Cell* pcell = &m.Cells[c1][cy][clipped.TLX];
                    for (long cx = clipped.TLX; cx < clipped.BRX; ++cx, ++pcell)
                        for (const Node* n = pcell->PFirstNode; n; n = n->PNext) {
                            Mapwho* pm = n->PMapwho;
                            if (pm->SearchID < SearchID) {
                                pm->SearchID = SearchID;
                                Thing* loop_thing = pm->Parent;
                                Perceive* tc;
                                if (loop_thing && loop_thing->GetTC(&tc) && filter_func(*loop_thing))
                                    tcs.push_back(tc);
                            }
                        }
                }
            }
        }
        AreaMaps.clear();
    }
};
static ThingMap g_map;
int main()
{
    Thing target = { 0, 99 };
    Perceive pc[4] = { { &target, 0 }, { &target, 1 }, { 0, 2 }, { &target, 3 } };
    Thing th[5] = { { &pc[0], 0 }, { &pc[1], 1 }, { &pc[2], 2 }, { 0, 3 }, { &pc[3], 4 } };
    Mapwho mw[6]; Node nd[8];
    for (int i = 0; i < 5; ++i) { mw[i].SearchID = 0; mw[i].Parent = &th[i]; }
    mw[5].SearchID = 0; mw[5].Parent = 0;                                  // a mapwho with no parent thing
    g_map.OX = 10; g_map.OY = 20;
    // thing 0 in layer 0 cell (1,1) and layer 1 cell (0,0) (found once); thing 1 + 2 chained in layer 0 cell (2,1) (2 perceives
    // nothing); thing 3 (no component) in (1,2); thing 4 in layer 1 cell (3,3) (outside the area at that layer); the parentless
    // mapwho in (2,2) ahead of thing 0 again.
    nd[0].PMapwho = &mw[0]; nd[0].PNext = 0; g_map.Cells[0][1][1].PFirstNode = &nd[0];
    nd[1].PMapwho = &mw[0]; nd[1].PNext = 0; g_map.Cells[1][0][0].PFirstNode = &nd[1];
    nd[2].PMapwho = &mw[1]; nd[2].PNext = &nd[3]; nd[3].PMapwho = &mw[2]; nd[3].PNext = 0; g_map.Cells[0][1][2].PFirstNode = &nd[2];
    nd[4].PMapwho = &mw[3]; nd[4].PNext = 0; g_map.Cells[0][2][1].PFirstNode = &nd[4];
    nd[5].PMapwho = &mw[4]; nd[5].PNext = 0; g_map.Cells[1][3][3].PFirstNode = &nd[5];
    nd[7].PMapwho = &mw[5]; nd[7].PNext = &nd[6]; nd[6].PMapwho = &mw[0]; nd[6].PNext = 0; g_map.Cells[0][2][2].PFirstNode = &nd[7];
    Tools t; t.All.push_back(&g_map); t.NoLookups = 0; t.NoThingsScanned = 5; t.SearchID = 0;
    Box area = { 11, 21, 13, 23 };                                         // local (1,1)-(3,3)
    IsPerceivingThing perceiving = { &target }; IsNot notAlerter = { 0 };
    Bind2 filter = { &perceiving, &notAlerter };
    std::vector<Perceive*> found;
    t.GetAllTCsInRoughArea(area, filter, found);
    CHECK(found.size() == 2);
    if (found.size() == 2) { CHECK(found[0]->Id == 0); CHECK(found[1]->Id == 1); }
    CHECK(t.NoLookups == 1 && t.SearchID == 1 && t.NoThingsScanned == 0 && t.AreaMaps.empty());
    notAlerter.Excluded = &th[0];                                          // new search id: thing 0 excluded, thing 1 again
    std::vector<Perceive*> again;
    t.GetAllTCsInRoughArea(area, filter, again);
    CHECK(again.size() == 1 && again[0]->Id == 1);
    CHECK(t.SearchID == 2);
    Box empty = { 11, 21, 11, 23 };                                        // layer 0 zero width; layer 1 spans x=0 (excluded thing 0)
    std::vector<Perceive*> none;
    t.GetAllTCsInRoughArea(empty, filter, none);
    CHECK(none.empty());
    if (g_fail) { printf("0084ba50_TEST FAIL\n"); return 1; }
    printf("0084ba50_TEST PASS\n");
    return 0;
}