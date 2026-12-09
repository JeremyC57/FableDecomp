// 007c5110 behaviour test: CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, list<CIntelligentPointer<CThingCreatureBase> >,
// CFilter_Bind2<CThingFilter_IsNot, CThingFilter_In2DRange> > (the engine/CThingSearchTools.h body on host stand-ins). Stand-ins: one thing map whose
// local area is the world area minus its origin, two layers (scale shift 0 and 1), cells of singly linked mapwho nodes, a search id per
// mapwho, a type-flag word per thing; IsNot compares the thing with the excluded one, In2DRange tests a squared 2D distance; the
// result is a std::list of pointers (the intelligent pointer's copy is a plain pointer copy here).
// Expected results are listed by hand from the fixture. C++03; VC7.1 /Od.
#include <stdio.h>
#include <vector>
#include <list>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)
struct Box { long TLX, TLY, BRX, BRY; long GetWidth() const { return BRX - TLX; } long GetHeight() const { return BRY - TLY; } };
struct Thing { unsigned long TypeFlags; float X, Y; int Id; };
struct Mapwho { unsigned long SearchID; Thing* Parent; };
struct Node { Mapwho* PMapwho; Node* PNext; };
struct Cell { Node* PFirstNode; };
static const long W = 8, H = 8, MaxLayers = 2;
static const long ScaleShift[MaxLayers] = { 0, 1 };
struct ThingMap { long OX, OY; Cell Cells[MaxLayers][H][W]; };
static const unsigned long CREATURE_FLAGS = 0xF;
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
    void Find(const Box& area, const Thing* is_not, float px, float py, float r, std::list<const Thing*>& things) {
        unsigned long flags = CREATURE_FLAGS;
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
                                const Thing* t = pm->Parent;
                                if ((t->TypeFlags & flags) == flags)
                                    if (t != is_not && (t->X - px) * (t->X - px) + (t->Y - py) * (t->Y - py) <= r * r)
                                        things.push_back(t);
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
    Thing th[5] = { { 0xF, 0, 0, 0 }, { 0x1F, 1, 1, 1 }, { 0x7, 0, 0, 2 }, { 0xF, 50, 50, 3 }, { 0xF, 0, 0, 4 } };
    Mapwho mw[5]; Node nd[7];
    for (int i = 0; i < 5; ++i) { mw[i].SearchID = 0; mw[i].Parent = &th[i]; }
    g_map.OX = 10; g_map.OY = 20;
    // thing 0 in layer 0 cell (1,1) and in layer 1 cell (0,0) (found once); thing 1 + 2 chained in layer 0 cell (2,1);
    // thing 3 in (1,2); thing 4 in layer 1 cell (3,3) (outside the area at that layer); thing 0 again in layer 0 cell (2,2).
    nd[0].PMapwho = &mw[0]; nd[0].PNext = 0; g_map.Cells[0][1][1].PFirstNode = &nd[0];
    nd[1].PMapwho = &mw[0]; nd[1].PNext = 0; g_map.Cells[1][0][0].PFirstNode = &nd[1];
    nd[2].PMapwho = &mw[1]; nd[2].PNext = &nd[3]; nd[3].PMapwho = &mw[2]; nd[3].PNext = 0; g_map.Cells[0][1][2].PFirstNode = &nd[2];
    nd[4].PMapwho = &mw[3]; nd[4].PNext = 0; g_map.Cells[0][2][1].PFirstNode = &nd[4];
    nd[5].PMapwho = &mw[4]; nd[5].PNext = 0; g_map.Cells[1][3][3].PFirstNode = &nd[5];
    nd[6].PMapwho = &mw[0]; nd[6].PNext = 0; g_map.Cells[0][2][2].PFirstNode = &nd[6];
    Tools t; t.All.push_back(&g_map); t.NoLookups = 0; t.NoThingsScanned = 5; t.SearchID = 0;
    Box area = { 11, 21, 13, 23 };                         // local (1,1)-(3,3)
    std::list<const Thing*> found;
    t.Find(area, 0, 0.0f, 0.0f, 5.0f, found);           // thing 2 lacks the creature flags, thing 3 is out of range, thing 4 outside the area
    CHECK(found.size() == 2);
    if (found.size() == 2) { CHECK(found.front()->Id == 0); CHECK(found.back()->Id == 1); }
    CHECK(t.NoLookups == 1 && t.SearchID == 1 && t.NoThingsScanned == 0 && t.AreaMaps.empty());
    std::list<const Thing*> again;
    again.push_back(&th[3]);
    t.Find(area, &th[0], 0.0f, 0.0f, 5.0f, again);       // new search id: thing 0 excluded, thing 1 appended after the existing entry
    CHECK(again.size() == 2 && again.front()->Id == 3 && again.back()->Id == 1);
    CHECK(t.SearchID == 2);
    Box empty = { 11, 21, 11, 23 };                       // layer 0: zero width, skipped; layer 1 still spans x=0 (only the excluded thing 0)
    std::list<const Thing*> none;
    t.Find(empty, &th[0], 0.0f, 0.0f, 5.0f, none);
    CHECK(none.empty());
    if (g_fail) { printf("007c5110_TEST FAIL\n"); return 1; }
    printf("007c5110_TEST PASS\n");
    return 0;
}