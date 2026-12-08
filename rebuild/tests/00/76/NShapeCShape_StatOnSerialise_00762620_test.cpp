// Behaviour test for 0x00762620 NShape::CShape::StatOnSerialise: the shape's keys are "Shape[<n>].Type" (default LEGACY_SHAPE_TYPE, which
// is the closed type), "Shape[<n>].size()" (default 0) and "Shape[<n>].pos[<i>].X/.Y/.Z" (default 0); each point is the read X/Y plus the
// map position (as float) and the read Z; a closed shape becomes a basic shape added to the manager and widens the bounds by its own XY box,
// a line shape becomes a track added to the manager, any other type adds nothing and leaves the bounds alone.
// Self-contained model of the row's logic.
#include <cstdio>
#include <cstring>
#include <string>
#include <map>
#include <vector>

struct P3 { float x, y, z; };
struct Box { float tlx, tly, brx, bry; };
static const char* CLOSED = "SHAPE_TYPE_CLOSED";
static const char* LINE = "SHAPE_TYPE_LINE";
static std::map<std::string, std::string> strs;
static std::map<std::string, double> nums;
struct Added { int kind; std::vector<P3> pts; };
static std::vector<Added> added;

static std::string I(long v) { char b[32]; sprintf(b, "%ld", v); return b; }
static std::string GetS(const std::string& k, const char* def) { std::map<std::string, std::string>::iterator it = strs.find(k); return it == strs.end() ? def : it->second; }
static double GetN(const std::string& k) { std::map<std::string, double>::iterator it = nums.find(k); return it == nums.end() ? 0.0 : it->second; }

static void StatOnSerialise(long n, long ox, long oy, Box& bounds)
{
    std::string def = "Shape[" + I(n) + "]";
    std::string type = GetS(def + ".Type", CLOSED);
    std::vector<P3> pts;
    long size = (long)GetN(def + ".size()");
    for (long i = 0; i != size; ++i) {
        std::string s = def + ".pos[" + I(i) + "]";
        P3 p; p.x = (float)ox + (float)GetN(s + ".X"); p.y = (float)oy + (float)GetN(s + ".Y"); p.z = (float)GetN(s + ".Z");
        pts.push_back(p);
    }
    if (type == CLOSED) {
        Box b; b.tlx = b.brx = pts[0].x; b.tly = b.bry = pts[0].y;
        for (size_t i = 1; i < pts.size(); ++i) {
            if (pts[i].x < b.tlx) b.tlx = pts[i].x; if (pts[i].y < b.tly) b.tly = pts[i].y;
            if (pts[i].x > b.brx) b.brx = pts[i].x; if (pts[i].y > b.bry) b.bry = pts[i].y;
        }
        if (b.tlx < bounds.tlx) bounds.tlx = b.tlx; if (b.tly < bounds.tly) bounds.tly = b.tly;
        if (b.brx > bounds.brx) bounds.brx = b.brx; if (b.bry > bounds.bry) bounds.bry = b.bry;
        Added a; a.kind = 0; a.pts = pts; added.push_back(a);
    } else if (type == LINE) {
        Added a; a.kind = 1; a.pts = pts; added.push_back(a);
    }
}

int main()
{
    int bad = 0;
    Box bounds = { 1e10f, 1e10f, -1e10f, -1e10f };
    // shape 0: no type key -> legacy (closed); two points; offset (100, 200)
    nums["Shape[0].size()"] = 2;
    nums["Shape[0].pos[0].X"] = 1; nums["Shape[0].pos[0].Y"] = 2; nums["Shape[0].pos[0].Z"] = 3;
    nums["Shape[0].pos[1].X"] = -5; nums["Shape[0].pos[1].Y"] = 7; nums["Shape[0].pos[1].Z"] = 9;
    StatOnSerialise(0, 100, 200, bounds);
    if (added.size() != 1 || added[0].kind != 0 || added[0].pts.size() != 2) bad |= 1;
    if (added[0].pts[1].x != 95.0f || added[0].pts[1].y != 207.0f || added[0].pts[1].z != 9.0f) bad |= 2;
    if (bounds.tlx != 95.0f || bounds.tly != 202.0f || bounds.brx != 101.0f || bounds.bry != 207.0f) bad |= 4;
    // shape 12: a line -> track, bounds untouched
    strs["Shape[12].Type"] = LINE; nums["Shape[12].size()"] = 1; nums["Shape[12].pos[0].X"] = 1000;
    StatOnSerialise(12, 0, 0, bounds);
    if (added.size() != 2 || added[1].kind != 1 || added[1].pts[0].x != 1000.0f || bounds.brx != 101.0f) bad |= 8;
    // shape 3: unknown type -> nothing added
    strs["Shape[3].Type"] = "SHAPE_TYPE_OTHER"; nums["Shape[3].size()"] = 1;
    StatOnSerialise(3, 0, 0, bounds);
    if (added.size() != 2) bad |= 16;
    if (bad) { printf("00762620_TEST FAIL %d\n", bad); return 1; }
    printf("00762620_TEST PASS\n");
    return 0;
}