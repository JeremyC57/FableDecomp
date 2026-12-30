// Behaviour test for 0x00A868C0: Flags: /O2 /Oy /W3 /d2inlT52
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_CIPHYSICS_DIVIDING_PLANE_PASS24
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTBRANCH_VIRTUAL_MODEL
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CREATE
#include "fable_assert.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/C3DTriangle2.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/CPhysicsFacesSegmentBranch.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
extern const float DELTA_NOTIONAL_ZERO; const float DELTA_NOTIONAL_ZERO = 0.0001f;
static void FillStack() { char room[0x1800]; memset(room, 0x5A, sizeof room); } static void (*Dirty)() = FillStack;   // so that a start value which is lost shows
struct Probe : CIPhysicsFacesSegmentBase {                                       // reaches the protected functions; never constructed
    static CPlane Plane(const CArray<C3DVector>& p, const CArray<C3DTriangle2>& f, const CArray<unsigned short>& i, long level) { return CalculateDividingPlane(p, f, i, level); }
    static bool Split(const CArray<C3DTriangle2>& f, const CArray<C3DVector>& p, const CArray<unsigned short>& i, long level, CPlane& plane, CArray<unsigned short>& a, CArray<unsigned short>& b) { Dirty(); return Calculate(f, p, i, level, plane, a, b); }
};
static CArray<C3DVector> g_points; static CArray<C3DTriangle2> g_faces;
static void Face(float az, float bz, float cz)                                    // a face whose corners have these heights; x and y are twice and three times as large
{
    float z[3] = { az, bz, cz }; unsigned short corner[3];
    for (int i = 0; i < 3; ++i) { corner[i] = (unsigned short)g_points.size(); C3DVector v; v.X = 2 * z[i]; v.Y = 3 * z[i]; v.Z = z[i]; g_points.push_back(v); }
    C3DTriangle2 face; memcpy(&face, corner, 6); g_faces.push_back(face);
}
static bool Near(float a, float b) { return a - b < 0.001f && b - a < 0.001f; }
static void Mesh(int low, int high, int across) { g_points.clear(); g_faces.clear(); int i; for (i = 0; i < low; ++i) Face(0, 0, 0); for (i = 0; i < high; ++i) Face(10, 10, 10); for (i = 0; i < across; ++i) Face(0, 10, 10); }
static CArray<unsigned short> All() { CArray<unsigned short> list; for (unsigned i = 0; i < g_faces.size(); ++i) list.push_back((unsigned short)i); return list; }
static bool Is(const CArray<unsigned short>& list, int from, int to, int extra) { if ((int)list.size() != to - from + (extra >= 0)) return false; for (int i = from; i < to; ++i) if (list[i - from] != i) return false; return extra < 0 || list[to - from] == extra; }
static int g_branches;
// Stand-ins.
CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>& faces, const CArray<C3DVector>& points, const CPlane& plane, const CArray<unsigned short>& up, const CArray<unsigned short>& down, long level) : ChildDividingPlane(plane)
{ ++g_branches; CHECK(&faces == &g_faces && &points == &g_points && level == 0 && Is(up, 20, 41, -1) && Is(down, 0, 20, 40)); }
CPhysicsFacesSegmentBranch::~CPhysicsFacesSegmentBranch() { Log("CPhysicsFacesSegmentBranch::~CPhysicsFacesSegmentBranch", this); }
long CPhysicsFacesSegmentBranch::GetNoFaces() const { Log("CPhysicsFacesSegmentBranch::GetNoFaces", this); return 0; }
long CPhysicsFacesSegmentLeaf::GetNoFaces() const { Log("CPhysicsFacesSegmentLeaf::GetNoFaces", this); return 0; }
void CPhysicsFacesSegmentBranch::GetPossibleCollisionSet(float, C3DVector const &, C3DVector const &, std::vector<long, std::allocator<long> > &) const { Log("CPhysicsFacesSegmentBranch::GetPossibleCollisionSet", this); }
void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float, C3DVector const &, C3DVector const &, std::vector<long, std::allocator<long> > &) const { Log("CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet", this); }
bool CPhysicsFacesSegmentBranch::HasChildren() const { Log("CPhysicsFacesSegmentBranch::HasChildren", this); return false; }
bool CPhysicsFacesSegmentLeaf::HasChildren() const { Log("CPhysicsFacesSegmentLeaf::HasChildren", this); return false; }
long CPhysicsFacesSegmentBranch::Sizeof() const { Log("CPhysicsFacesSegmentBranch::Sizeof", this); return 0; }

static void TestPlane()                                                          // 0x00A86110
{
    g_points.clear(); g_faces.clear(); Face(0, 2, 4); CArray<unsigned short> all = All();
    // The middle of the box is 2; the corners b, c, c lie 0, 2 and 2 above it; a third of their sum, and the middle again: 3.33333.
    CPlane z = Probe::Plane(g_points, g_faces, all, 0), x = Probe::Plane(g_points, g_faces, all, 1), y = Probe::Plane(g_points, g_faces, all, 2); float* f = (float*)&z;
    CHECK(f[0] == 0 && f[1] == 0 && f[2] == 1 && Near(f[3], 3.33333f)); f = (float*)&x;
    CHECK(f[0] == 1 && f[1] == 0 && f[2] == 0 && Near(f[3], 6.66667f)); f = (float*)&y;
    CHECK(f[0] == 0 && f[1] == 1 && f[2] == 0 && Near(f[3], 10.0f));
    Face(4, 4, 4); all = All(); z = Probe::Plane(g_points, g_faces, all, 0); f = (float*)&z; CHECK(Near(f[3], 3.66667f));      // the mean of both faces
    CArray<unsigned short> second; second.push_back(1); z = Probe::Plane(g_points, g_faces, second, 0); f = (float*)&z; CHECK(Near(f[3], 4.0f));   // only the listed faces count
}
static void TestSplit()                                                          // 0x00A868C0
{
    CPlane plane; memset(&plane, 0, sizeof plane); CArray<unsigned short> up, down;
    Mesh(20, 20, 0); CHECK(!Probe::Split(g_faces, g_points, All(), 0, plane, up, down) && up.size() == 0 && down.size() == 0);     // 40 faces stay together
    Mesh(20, 20, 1); CHECK(!Probe::Split(g_faces, g_points, All(), 9, plane, up, down) && up.size() == 0 && down.size() == 0);     // the deepest level
    CHECK(Probe::Split(g_faces, g_points, All(), 0, plane, up, down));
    CHECK(Is(up, 20, 41, -1) && Is(down, 0, 20, 40)); float* f = (float*)&plane; CHECK(f[2] == 1 && f[3] > 4 && f[3] < 6);           // the face across the plane is in both lists
}
// Faces whose corners lie anywhere, also exactly on the plane: every face goes into the list of each side that it touches, and the plane is the one of CalculateDividingPlane.
static unsigned long g_seed = 7; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)(g_seed >> 16 & 0x7fff) % n; }
static void TestSides()
{
    int both = 0, one = 0; for (int k = 0; k < 60; ++k) {
        g_points.clear(); g_faces.clear(); int n = 41 + Rnd(20), i; for (i = 0; i < n * 3; ++i) { C3DVector v; v.X = (float)(Rnd(9) - 4); v.Y = (float)(Rnd(7) - 3); v.Z = (float)(Rnd(5) - 2); g_points.push_back(v); }
        for (i = 0; i < n; ++i) { unsigned short corner[3]; for (int j = 0; j < 3; ++j) corner[j] = (unsigned short)Rnd(n * 3); C3DTriangle2 face; memcpy(&face, corner, 6); g_faces.push_back(face); }
        CArray<unsigned short> part, up, down; for (i = n; i--; ) part.push_back((unsigned short)i); CPlane plane, want = Probe::Plane(g_points, g_faces, part, k % 3); memset(&plane, 0x5A, sizeof plane); CHECK(Probe::Split(g_faces, g_points, part, k % 3, plane, up, down)); CHECK(!memcmp(&plane, &want, sizeof plane));
        float* f = (float*)&want; unsigned u = 0, d = 0; for (i = n; i--; ) { bool above = true, below = true; for (int j = 0; j < 3; ++j) { const C3DVector& p = g_points[g_faces[i].GetVertexIndex(j)]; float at = p.X * f[0] + p.Y * f[1] + p.Z * f[2] - f[3]; if (!(at > -0.0001f)) above = false; if (!(at < 0.0001f)) below = false; }
            if (above || !below) { CHECK(u < up.size() && up[u] == i); ++u; } if (!above) { CHECK(d < down.size() && down[d] == i); ++d; } if (!above && !below) ++both; else ++one; }
        CHECK(u == up.size() && d == down.size());
    }
    CHECK(both > 100 && one > 100);
}
struct List { unsigned short* first; unsigned short* last; unsigned short* end; };
static void TestCreate()                                                         // 0x00A86CD0
{
    Mesh(0, 0, 0); void* leaf = (void*)CIPhysicsFacesSegmentBase::Create(g_faces, g_points); CHECK(leaf && g_branches == 0 && At<List>(leaf, 4).first == At<List>(leaf, 4).last);
    void** table = *(void***)leaf;
    Mesh(20, 20, 0); leaf = (void*)CIPhysicsFacesSegmentBase::Create(g_faces, g_points); CHECK(leaf && *(void***)leaf == table && g_branches == 0);   // 40 faces: one leaf with all of them
    List& list = At<List>(leaf, 4); CHECK(list.last - list.first == 40); for (int i = 0; i < 40 && i < list.last - list.first; ++i) CHECK(list.first[i] == i);
    Mesh(20, 20, 1); void* branch = (void*)CIPhysicsFacesSegmentBase::Create(g_faces, g_points); CHECK(branch && g_branches == 1 && *(void***)branch != table);   // 41 faces: the stand-in looks at the lists
}
static void Test() { TestPlane(); TestSplit(); TestSides(); TestCreate(); }

int main()
{
    Test();
    printf(g_fails ? "00a868c0_TEST FAIL\n" : "00a868c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
