// Test (wfm4 NAVQT; R-WFM4-1 pattern): the row's own code on the real classes. It compiles against engine/CNavQuadTreeNode.h with
// the row's opt-ins and pastes the row body verbatim below. The externals it reaches are instrumented: C2DBoxF::ContainsPoint
// (0x00A76640 calls the out-of-line 0x00535CD0 for the last two corners; the stub logs each call and answers with retail's half-open
// rule) and the level table 0x0129DCAC (g_QuadTreeLevelSizes, retail values). Checks: the result against an independent corner
// oracle over a grid of nodes and areas, the early false for no areas (no call), the stop at the first area that holds a corner, and
// the ContainsPoint call log (only after both expanded corners miss; the bottom-left then the bottom-right corner, on that area).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTreeNode.h"
#include <stdio.h>

// ---- row text (verbatim) ----
bool CNavQuadTreeNode::GoToHigherDetail(const std::vector<C2DBoxF>& detailed_areas) const
{
    std::vector<C2DBoxF>::const_iterator area = detailed_areas.begin();
    std::vector<C2DBoxF>::const_iterator end = detailed_areas.end();
    if (area == end)
        return false;
    C2DBoxF box = GetAreaCovering();
    for (; area != end; ++area) {
        if ((box.TLX >= area->TLX && box.TLX < area->BRX && box.TLY >= area->TLY && box.TLY < area->BRY)
            || (box.BRX >= area->TLX && box.BRX < area->BRX && box.TLY >= area->TLY && box.TLY < area->BRY)
            || area->ContainsPoint(C2DVector(box.TLX, box.BRY)) || area->ContainsPoint(C2DVector(box.BRX, box.BRY)))
            return true;
    }
    return false;
}
// ---- end of row text ----

const float g_QuadTreeLevelSizes[7] = { 32.0f, 16.0f, 8.0f, 4.0f, 2.0f, 1.0f, 0.5f };   // 0x0129DCAC

struct Call { const C2DBoxF* area; float x, y; };
static Call g_calls[64];
static int g_ncalls;
bool C2DBoxF::ContainsPoint(const C2DVector& point) const
{
    if (g_ncalls < 64) { g_calls[g_ncalls].area = this; g_calls[g_ncalls].x = point.X; g_calls[g_ncalls].y = point.Y; }
    ++g_ncalls;
    return point.X >= TLX && point.X < BRX && point.Y >= TLY && point.Y < BRY;
}

struct Access : CNavQuadTreeNode {                 // reaches the protected members (test state, member under test); never constructed
    void Set(float x, float y, unsigned char level) { Position.X = x; Position.Y = y; QuadTreeLevel = level; }
    bool Call(const std::vector<C2DBoxF>& v) const { return GoToHigherDetail(v); }
};

static int fails, cases;
static void expect(bool ok, const char* what, int k) { if (!ok) { ++fails; printf("FAIL case %d: %s\n", k, what); } }
static bool In(const C2DBoxF& a, float x, float y) { return x >= a.TLX && x < a.BRX && y >= a.TLY && y < a.BRY; }

static void run(float px, float py, unsigned char level, const std::vector<C2DBoxF>& areas)
{
    static double storage[sizeof(CNavQuadTreeNode) / sizeof(double) + 1];
    Access* n = (Access*)storage;
    n->Set(px, py, level);
    float h = g_QuadTreeLevelSizes[level] * 0.5f;
    float l = px - h, t = py - h, r = h + px, b = h + py;
    // independent oracle: the first area holding any corner, and the ContainsPoint calls made before it is found
    bool want = false; int wantCalls = 0; Call log[64]; int nl = 0;
    for (size_t i = 0; i < areas.size() && !want; ++i) {
        const C2DBoxF& a = areas[i];
        if (In(a, l, t) || In(a, r, t)) { want = true; break; }
        log[nl].area = &areas[i]; log[nl].x = l; log[nl].y = b; ++nl; ++wantCalls;
        if (In(a, l, b)) { want = true; break; }
        log[nl].area = &areas[i]; log[nl].x = r; log[nl].y = b; ++nl; ++wantCalls;
        if (In(a, r, b)) { want = true; break; }
    }
    g_ncalls = 0;
    bool got = n->Call(areas);
    int k = ++cases;
    expect(got == want, "result", k);
    expect(g_ncalls == wantCalls, "ContainsPoint call count", k);
    for (int i = 0; i < nl && i < g_ncalls; ++i)
        expect(g_calls[i].area == log[i].area && g_calls[i].x == log[i].x && g_calls[i].y == log[i].y, "ContainsPoint area / corner order", k);
}

static C2DBoxF Box(float l, float t, float r, float b) { C2DBoxF x(l, t, r, b); return x; }

int main()
{
    std::vector<C2DBoxF> none;
    run(10.0f, 10.0f, 1, none);                                         // no areas: false, no call
    const float edges[6] = { -40.0f, 2.0f, 6.0f, 9.5f, 14.0f, 30.0f };
    for (int level = 0; level < 7; ++level)
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < 6; ++j)
                for (int w = 0; w < 3; ++w) {
                    std::vector<C2DBoxF> areas;
                    areas.push_back(Box(100.0f, 100.0f, 110.0f, 110.0f));    // far: never holds a corner
                    float e = edges[i], f = edges[j], s = 4.0f + 6.0f * w;
                    areas.push_back(Box(e, f, e + s, f + s));
                    areas.push_back(Box(f, e, f + s + 1.0f, e + s));
                    run(10.0f, 10.0f, (unsigned char)level, areas);
                }
    // each corner alone, on the half-open edges (node 6..14 at level 1)
    std::vector<C2DBoxF> one(1);
    one[0] = Box(0, 0, 6.5f, 6.5f);   run(10.0f, 10.0f, 1, one);        // top-left only
    one[0] = Box(13, 0, 20, 6.5f);    run(10.0f, 10.0f, 1, one);        // top-right only
    one[0] = Box(0, 13, 6.5f, 20);    run(10.0f, 10.0f, 1, one);        // bottom-left only (first ContainsPoint)
    one[0] = Box(13, 13, 20, 20);     run(10.0f, 10.0f, 1, one);        // bottom-right only (second ContainsPoint)
    one[0] = Box(14, 0, 20, 20);      run(10.0f, 10.0f, 1, one);        // the right edge x = 14 is inside (>= TLX)
    one[0] = Box(0, 0, 14, 14);       run(10.0f, 10.0f, 1, one);        // the far edges are outside, top-left holds
    one[0] = Box(7, 7, 13, 13);       run(10.0f, 10.0f, 1, one);        // inside the square, no corner: false
    one[0] = Box(0, 0, 6, 6);         run(10.0f, 10.0f, 1, one);        // ends exactly at the corner: false
    if (fails) { printf("00a76640_TEST FAIL (%d)\n", fails); return 1; }
    printf("00a76640_TEST PASS (%d cases)\n", cases);
    return 0;
}
