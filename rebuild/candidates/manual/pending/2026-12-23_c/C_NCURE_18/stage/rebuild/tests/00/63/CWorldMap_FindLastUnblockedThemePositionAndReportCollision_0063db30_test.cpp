// Behaviour test for 0x0063DB30 CWorldMap::FindLastUnblockedThemePositionAndReportCollision, linked with the row's object: the line is walked cell by cell; where it dips below the highest theme point of a cell it is
// cut with the two triangles of the cell (which two depends on the cell's parity), and the first cut is the result, if it lies on a map inside the area.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
#include <math.h>
class C3DVector { public: float X, Y, Z; };
class C2DCoordI { public: C2DCoordI(long x, long y) : X(x), Y(y) { } long X, Y; };
extern const float DELTA_NOTIONAL_ZERO = 0.001f;
unsigned long GFastOneOverSqrtTable[128];
static void MakeTable()                                                                                  // eight bits of 2 / sqrt(m), m = 1..2 with the lowest exponent bit set, 2..4 without
{
    for (int i = 0; i < 128; ++i) { double m = (1 + ((i & 63) + 0.5) / 64) * (i & 64 ? 1 : 2); int f = (int)((2 / sqrt(m) - 1) * 256); GFastOneOverSqrtTable[i] = f > 255 ? 255 : f; }
}
class CPlane { public: bool Initialise(const C3DVector& a, const C3DVector& b, const C3DVector& c); bool GetIntersectionWithLine(const C3DVector& p, const C3DVector& d, C3DVector* hit) const; C3DVector Normal; float Distance; };
static int g_planes = 0;
bool CPlane::Initialise(const C3DVector& a, const C3DVector& b, const C3DVector& c)                       // the normal looks down, as a line from above meets it
{
    float ux = b.X - a.X, uy = b.Y - a.Y, uz = b.Z - a.Z, vx = c.X - a.X, vy = c.Y - a.Y, vz = c.Z - a.Z;
    Normal.X = uy * vz - uz * vy; Normal.Y = uz * vx - ux * vz; Normal.Z = ux * vy - uy * vx; if (Normal.Z > 0) { Normal.X = -Normal.X; Normal.Y = -Normal.Y; Normal.Z = -Normal.Z; }
    Distance = Normal.X * a.X + Normal.Y * a.Y + Normal.Z * a.Z; ++g_planes; return true;
}
bool CPlane::GetIntersectionWithLine(const C3DVector& p, const C3DVector& d, C3DVector* hit) const
{
    float along = Normal.X * d.X + Normal.Y * d.Y + Normal.Z * d.Z; if (fabs(along) < 1e-6) return false;
    float t = (Distance - Normal.X * p.X - Normal.Y * p.Y - Normal.Z * p.Z) / along; hit->X = p.X + t * d.X; hit->Y = p.Y + t * d.Y; hit->Z = p.Z + t * d.Z; return true;
}
class CWorldMap {
public:
    bool FindLastUnblockedThemePositionAndReportCollision(const C3DVector& from, const C3DVector& to, C3DVector& result) const;
    float GetThemeSizeZAt(const C3DVector& p) const; bool IsPosInMap(const C3DVector& p) const;
protected:
    bool CreateLineSegment(const C3DVector* pos, const C3DVector* to, C3DVector* next, C3DVector* cell) const; float FindMaxThemeZInCell(const C3DVector* cell) const;
    bool PointIsWithinCellBL(const C3DVector* p, const C3DVector* cell) const; bool PointIsWithinCellBR(const C3DVector* p, const C3DVector* cell) const;
    bool PointIsWithinCellTL(const C3DVector* p, const C3DVector* cell) const; bool PointIsWithinCellTR(const C3DVector* p, const C3DVector* cell) const;
    bool PointIsWithinLineSegment(const C3DVector* p, const C3DVector* a, const C3DVector* b) const;
    static const C2DCoordI LineCollisionAround4Square[4];
};
const C2DCoordI CWorldMap::LineCollisionAround4Square[4] = { C2DCoordI(0, 0), C2DCoordI(1, 0), C2DCoordI(1, 1), C2DCoordI(0, 1) };
static float g_height = 0; static bool g_inMap = true; static long g_map = 3;
float CWorldMap::GetThemeSizeZAt(const C3DVector&) const { return g_height; }                             // a flat theme
bool CWorldMap::IsPosInMap(const C3DVector&) const { return g_inMap; }
bool CWorldMap::CreateLineSegment(const C3DVector* pos, const C3DVector* to, C3DVector* next, C3DVector* cell) const   // one cell along x
{
    cell->X = (float)floor(pos->X + 0.0001f); cell->Y = (float)floor(pos->Y); cell->Z = 0; Word("cell "); Number((long)cell->X); Word("; ");
    if (cell->X + 1 >= to->X) { *next = *to; return false; }
    float t = (cell->X + 1 - pos->X) / (to->X - pos->X); next->X = cell->X + 1; next->Y = pos->Y + t * (to->Y - pos->Y); next->Z = pos->Z + t * (to->Z - pos->Z); return true;
}
float CWorldMap::FindMaxThemeZInCell(const C3DVector*) const { return g_height; }
bool CWorldMap::PointIsWithinCellBL(const C3DVector* p, const C3DVector* c) const { Word("BL; "); return p->X - c->X <= p->Y - c->Y; }
bool CWorldMap::PointIsWithinCellTR(const C3DVector* p, const C3DVector* c) const { Word("TR; "); return p->X - c->X >= p->Y - c->Y; }
bool CWorldMap::PointIsWithinCellTL(const C3DVector* p, const C3DVector* c) const { Word("TL; "); return p->X - c->X + p->Y - c->Y <= 1; }
bool CWorldMap::PointIsWithinCellBR(const C3DVector* p, const C3DVector* c) const { Word("BR; "); return p->X - c->X + p->Y - c->Y >= 1; }
bool CWorldMap::PointIsWithinLineSegment(const C3DVector* p, const C3DVector* a, const C3DVector* b) const { return p->X >= a->X - 0.001f && p->X <= b->X + 0.001f; }
static long __fastcall GetMapNumberAt(void*, int, const C2DCoordI& at) { Word("map "); Number(at.X); Word(","); Number(at.Y); Word("; "); return g_map; }
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }
static char g_world[0xd8]; static C3DVector g_result;
static bool Run(float x0, float y0, float z0, float x1, float y1, float z1)
{
    C3DVector from = { x0, y0, z0 }, to = { x1, y1, z1 }; g_words[0] = 0; g_planes = 0;
    return ((CWorldMap*)g_world)->FindLastUnblockedThemePositionAndReportCollision(from, to, g_result);
}
static bool At3(float x, float y, float z) { return fabs(g_result.X - x) < 0.01f && fabs(g_result.Y - y) < 0.01f && fabs(g_result.Z - z) < 0.01f; }

int main()
{
    MakeTable(); static void* table[40]; for (int i = 0; i < 40; ++i) table[i] = (void*)UnusedSlot; table[17] = (void*)GetMapNumberAt; Put(g_world, 0, (void*)table);
    Put(g_world, 0x5c, 0L); Put(g_world, 0x60, 0L); Put(g_world, 0x64, 10L); Put(g_world, 0x68, 8L);          // Area: x 0..10, y 0..8
    CHECK(Run(0.5f, 0.25f, 2, 3.5f, 0.25f, -1) && At3(2.5f, 0.25f, 0) && strcmp(g_words, "cell 0; cell 1; cell 2; TL; map 2,0; ") == 0 && g_planes == 1);   // an even cell, first triangle
    CHECK(Run(0.5f, 0.75f, 2, 3.5f, 0.75f, -1) && At3(2.5f, 0.75f, 0) && strcmp(g_words, "cell 0; cell 1; cell 2; TL; BR; map 2,0; ") == 0 && g_planes == 2);   // its second one
    CHECK(Run(1.5f, 0.25f, 2, 4.5f, 0.25f, -1) && At3(3.5f, 0.25f, 0) && strcmp(g_words, "cell 1; cell 2; cell 3; TR; map 3,0; ") == 0);                       // an odd cell
    CHECK(Run(1.5f, 0.75f, 2, 4.5f, 0.75f, -1) && At3(3.5f, 0.75f, 0) && strcmp(g_words, "cell 1; cell 2; cell 3; TR; BL; map 3,0; ") == 0);
    CHECK(!Run(0.5f, 0.25f, 3, 3.5f, 0.25f, 2) && At3(3.5f, 0.25f, 2) && strcmp(g_words, "cell 0; cell 1; cell 2; cell 3; map 3,0; ") == 0 && g_planes == 0);   // never below the theme
    CHECK(!Run(2.5f, 0.25f, -1, 2.5f, 0.25f, -1) && At3(2.5f, 0.25f, -1) && strcmp(g_words, "map 2,0; ") == 0);                                              // no way to go
    CHECK(!Run(10.5f, 0.25f, 2, 13.5f, 0.25f, -1) && At3(12.5f, 0.25f, 0) && strstr(g_words, "map") == 0);                                                     // the cut lies outside the area
    CHECK(!Run(0.5f, 8.25f, 2, 3.5f, 8.25f, -1) && strstr(g_words, "map") == 0);
    g_map = 0; CHECK(!Run(0.5f, 0.25f, 2, 3.5f, 0.25f, -1) && At3(2.5f, 0.25f, 0)); g_map = 3;                                                             // no map there
    g_inMap = false; g_height = 1; CHECK(Run(0.5f, 0.25f, 2, 3.5f, 0.25f, -1) && At3(2.5f, 0.25f, 0)); CHECK(strstr(g_words, "cell 1; ") != 0);                  // corners off the map lie at 0
    puts("0063db30_TEST PASS");
    return 0;
}
